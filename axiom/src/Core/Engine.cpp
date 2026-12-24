#include "Core/Engine.hpp"

#include <cstring>

#include "ArchivoRegularTTF.h"
#include "Assets/Defaults.hpp"
#include "Core/Debug.hpp"
#include "Core/Profile.hpp"
#include "Core/Utils.hpp"
#include "ECS/Defaults.hpp"
#include "ImGuizmo.h"
#include "SDL3/SDL.h"
#include "VkSDL.h"
#include "backends/imgui_impl_vulkan.h"
#include "imgui.h"
#include "nanovg.h"
#include "vfspp/NativeFileSystem.hpp"
#include "vfspp/VirtualFileSystem.hpp"
#include "vku/Init.h"
#include "vku/Texture.h"

axm::AxiomEngine::AxiomEngine() : m_FileSystem(MakeUnique<vfspp::VirtualFileSystem>()), m_AssetManager(*m_FileSystem) {}

axm::AxiomEngine axm::AxiomEngine::Init()
{
	PROFILE_SCOPE()

	AxiomEngine    engine   = {};

	const uint32_t MAX_MIPS = 16;

	vku::textures::CreateImageSampler(engine.m_Renderer.m_GPU->m_VK,
	                                  MAX_MIPS,
	                                  VK_FILTER_LINEAR,
	                                  VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
	                                  engine.m_Renderer.m_GPU->m_Samplers.m_LinearClampSampler);
	vku::textures::CreateImageSampler(engine.m_Renderer.m_GPU->m_VK,
	                                  MAX_MIPS,
	                                  VK_FILTER_LINEAR,
	                                  VK_SAMPLER_ADDRESS_MODE_REPEAT,
	                                  engine.m_Renderer.m_GPU->m_Samplers.m_LinearWrapSampler);
	vku::textures::CreateImageSampler(engine.m_Renderer.m_GPU->m_VK,
	                                  MAX_MIPS,
	                                  VK_FILTER_NEAREST,
	                                  VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
	                                  engine.m_Renderer.m_GPU->m_Samplers.m_NearestClampSampler);
	vku::textures::CreateImageSampler(engine.m_Renderer.m_GPU->m_VK,
	                                  MAX_MIPS,
	                                  VK_FILTER_NEAREST,
	                                  VK_SAMPLER_ADDRESS_MODE_REPEAT,
	                                  engine.m_Renderer.m_GPU->m_Samplers.m_NearestWrapSampler);

	auto* windowHandle = static_cast<vku::VulkanAPIWindowHandle_SDL*>(engine.m_Renderer.m_GPU->m_VK.m_WindowHandle);
	if (!windowHandle || !windowHandle->m_SdlWindow)
	{
		AXM_LOG_ERROR("Failed to obtain SDL window handle from vku backend");
		return AxiomEngine::BAD();
	}
	engine.m_Window.m_Window = windowHandle->m_SdlWindow;
	int width = 0, height = 0;
	SDL_MaximizeWindow(windowHandle->m_SdlWindow);
	SDL_GetWindowSizeInPixels(engine.m_Window.m_Window, &width, &height);
	engine.m_Window.m_Width  = CAST(width, u32);
	engine.m_Window.m_Height = CAST(height, u32);

	// TODO (LiamD) : Move this to somewhere more appropriate.
	ImFontConfig cfg;
	cfg.FontDataOwnedByAtlas = false;
	ImGui::GetIO().FontDefault =
	        ImGui::GetIO().Fonts->AddFontFromMemoryTTF(&archivo_regular_ttf[0], archivo_regular_ttf_size, 14.0f, &cfg);

	engine.m_OK      = true;
	engine.m_Running = engine.m_Renderer.m_GPU->m_VK.m_ShouldRun;

	if (!engine.m_FileSystem->CreateFileSystem<vfspp::NativeFileSystem>("/", "resources"))
	{
		AXM_LOG_ERROR("Failed to initalize virtual file system");
		return AxiomEngine::BAD();
	}
	AddDefaultAssetHandlers(engine);
	AddDefaultECSSystems(engine);
	AXM_FLUSH_LOG();
	return engine;
}

axm::AxiomEngine axm::AxiomEngine::BAD()
{
	PROFILE_SCOPE()
	Unique<vfspp::VirtualFileSystem> vfs = MakeUnique<vfspp::VirtualFileSystem>();
	AxiomEngine                      engine;
	engine.m_OK      = false;
	engine.m_Running = false;
	return engine;
}

axm::AxiomEngine::~AxiomEngine()
{
	PROFILE_SCOPE()
	Quit();
}

void axm::AxiomEngine::Quit()
{
	PROFILE_SCOPE()
	if (m_Quit)
	{
		return;
	}
	m_Quit    = true;
	m_Running = false;

	// Assets and renderer resources must release their Vulkan handles before
	// the GPU tears down the device and window.
	m_AssetManager.Shutdown();
	m_Renderer.Shutdown();
}

bool axm::AxiomEngine::PreFrame()
{
	PROFILE_SCOPE()

	m_AssetManager.Update();
	m_FrameTimer.Reset();
	m_Input.ClearInputs();

	auto* sdlBackend      = static_cast<vku::VkSDL*>(m_Renderer.m_GPU->m_VK.m_Backend.get());
	sdlBackend->m_OnEvent = [this](SDL_Event& event) { m_Input.HandleFrameInputEvent(event); };

	// Polls events (feeding the input hook above), rebuilds the ImGui frame and
	// waits for/acquires the next swapchain image.
	m_Renderer.m_GPU->m_VK.m_Backend->PreFrame(m_Renderer.m_GPU->m_VK);

	sdlBackend->m_OnEvent = nullptr;

	ImGuizmo::BeginFrame();

	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(m_Window.m_Window, &w, &h);
	if (w > 0 && h > 0)
	{
		m_Window.m_Width  = CAST(w, u32);
		m_Window.m_Height = CAST(h, u32);
	}

	m_Running = m_Renderer.m_GPU->m_VK.m_ShouldRun;

	nvgBeginFrame(m_Renderer.m_GPU->m_VK.m_NanoVG,
	              static_cast<float>(m_Renderer.m_GPU->m_VK.m_SwapChainImageExtent.width),
	              static_cast<float>(m_Renderer.m_GPU->m_VK.m_SwapChainImageExtent.height),
	              1.0);
	Im3d::NewFrame();

	return m_Renderer.m_GPU->m_VK.m_FrameValid;
}

void axm::AxiomEngine::PostFrame()
{
	PROFILE_SCOPE()

	m_Renderer.m_GPU->m_VK.m_Backend->PostFrame(m_Renderer.m_GPU->m_VK);

	m_FrameTime = m_FrameTimer.ElapsedMillisecondsF();
	m_DeltaTime =
	        m_FrameTime / 1000.0f;  // Don't call m_FrameTimer again to make sure we use the exact same timing value

	AXM_FLUSH_LOG();
}

void axm::AxiomEngine::OnWindowResized(SDL_Event& ev)
{
	PROFILE_SCOPE()
	(void) ev;
	if (m_Window.m_Window == nullptr)
	{
		return;
	}

	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(m_Window.m_Window, &w, &h);
	if (w > 0 && h > 0)
	{
		m_Window.m_Width  = CAST(w, u32);
		m_Window.m_Height = CAST(h, u32);
	}
}
