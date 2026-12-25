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
#include "imgui.h"
#include "vfspp/NativeFileSystem.hpp"
#include "vfspp/VirtualFileSystem.hpp"
#include "vku/Init.h"
#include "vku/Texture.h"

axm::AxiomEngine::AxiomEngine() : m_FileSystem(MakeUnique<vfspp::VirtualFileSystem>()), m_AssetManager(*m_FileSystem) {}

axm::Renderer& axm::AxiomEngine::Renderer()
{
	return m_Renderer;
}

const axm::Renderer& axm::AxiomEngine::Renderer() const
{
	return m_Renderer;
}

axm::GPU& axm::AxiomEngine::GPU()
{
	return *m_Renderer.m_GPU;
}

const axm::GPU& axm::AxiomEngine::GPU() const
{
	return *m_Renderer.m_GPU;
}

vku::VkState& axm::AxiomEngine::VK()
{
	return GPU().VK();
}

const vku::VkState& axm::AxiomEngine::VK() const
{
	return GPU().VK();
}

axm::AssetManager& axm::AxiomEngine::Assets()
{
	return m_AssetManager;
}

const axm::AssetManager& axm::AxiomEngine::Assets() const
{
	return m_AssetManager;
}

axm::Input& axm::AxiomEngine::GetInput()
{
	return m_Input;
}

axm::Window& axm::AxiomEngine::GetWindow()
{
	return m_Window;
}

bool axm::AxiomEngine::Running() const
{
	return m_Running;
}

bool axm::AxiomEngine::InitializeRenderer()
{
	PROFILE_SCOPE()
	if (!m_Renderer.Initialize())
	{
		return false;
	}

	vku::VkState&      vk       = VK();
	constexpr uint32_t MAX_MIPS = 16;
	Samplers&          samplers = m_Renderer.GetGPU().GetSamplers();

	vku::textures::CreateImageSampler(
	        vk, MAX_MIPS, VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, samplers.m_LinearClampSampler);
	vku::textures::CreateImageSampler(
	        vk, MAX_MIPS, VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_REPEAT, samplers.m_LinearWrapSampler);
	vku::textures::CreateImageSampler(
	        vk, MAX_MIPS, VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, samplers.m_NearestClampSampler);
	vku::textures::CreateImageSampler(
	        vk, MAX_MIPS, VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_REPEAT, samplers.m_NearestWrapSampler);
	return true;
}

bool axm::AxiomEngine::InitializeWindow()
{
	PROFILE_SCOPE()
	auto* windowHandle = static_cast<vku::VulkanAPIWindowHandle_SDL*>(VK().m_WindowHandle);
	if (!windowHandle || !windowHandle->m_SdlWindow)
	{
		AXM_LOG_ERROR("Failed to obtain SDL window handle from vku backend");
		return false;
	}

	m_Window.m_Window = windowHandle->m_SdlWindow;
	int width         = 0;
	int height        = 0;
	SDL_MaximizeWindow(windowHandle->m_SdlWindow);
	SDL_GetWindowSizeInPixels(windowHandle->m_SdlWindow, &width, &height);
	m_Window.m_Width  = CAST(width, u32);
	m_Window.m_Height = CAST(height, u32);
	return true;
}

bool axm::AxiomEngine::InitializeUI()
{
	PROFILE_SCOPE()
	ImFontConfig cfg;
	cfg.FontDataOwnedByAtlas = false;
	ImGui::GetIO().FontDefault =
	        ImGui::GetIO().Fonts->AddFontFromMemoryTTF(&archivo_regular_ttf[0], archivo_regular_ttf_size, 14.0f, &cfg);
	return ImGui::GetIO().FontDefault != nullptr;
}

bool axm::AxiomEngine::InitializeFileSystem()
{
	PROFILE_SCOPE()
	if (!m_FileSystem->CreateFileSystem<vfspp::NativeFileSystem>("/", "resources"))
	{
		AXM_LOG_ERROR("Failed to initalize virtual file system");
		return false;
	}
	return true;
}

void axm::AxiomEngine::RegisterDefaults()
{
	PROFILE_SCOPE()
	AddDefaultAssetHandlers(*this);
	AddDefaultECSSystems(*this);
}

axm::AxiomEngine axm::AxiomEngine::Init()
{
	PROFILE_SCOPE()
	AxiomEngine engine = {};

	if (!engine.InitializeRenderer())
	{
		return AxiomEngine::BAD();
	}
	if (!engine.InitializeWindow())
	{
		return AxiomEngine::BAD();
	}
	if (!engine.InitializeUI())
	{
		return AxiomEngine::BAD();
	}
	if (!engine.InitializeFileSystem())
	{
		return AxiomEngine::BAD();
	}

	engine.RegisterDefaults();
	engine.m_OK      = true;
	engine.m_Running = engine.VK().m_ShouldRun;
	AXM_FLUSH_LOG();
	return engine;
}

axm::AxiomEngine axm::AxiomEngine::BAD()
{
	PROFILE_SCOPE()
	AxiomEngine engine;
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

	auto* sdlBackend      = static_cast<vku::VkSDL*>(VK().m_Backend.get());
	sdlBackend->m_OnEvent = [this](SDL_Event& event) { m_Input.HandleFrameInputEvent(event); };

	// Polls events (feeding the input hook above), rebuilds the ImGui frame and
	// waits for/acquires the next swapchain image.
	VK().m_Backend->PreFrame(VK());

	sdlBackend->m_OnEvent = nullptr;

	ImGuizmo::BeginFrame();

	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(m_Window.m_Window, &w, &h);
	if (w > 0 && h > 0)
	{
		m_Window.m_Width  = CAST(w, u32);
		m_Window.m_Height = CAST(h, u32);
	}

	m_Running = VK().m_ShouldRun;

	GPU().NanoVG().BeginFrame(static_cast<float>(VK().m_SwapChainImageExtent.width),
	                          static_cast<float>(VK().m_SwapChainImageExtent.height),
	                          1.0f);
	GPU().Im3d().BeginFrame();

	return VK().m_FrameValid;
}

void axm::AxiomEngine::PostFrame()
{
	PROFILE_SCOPE()

	VK().m_Backend->PostFrame(VK());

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
