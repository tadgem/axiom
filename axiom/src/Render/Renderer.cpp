#include "Render/Renderer.hpp"

#include "Core/Profile.hpp"
#include "Core/VkuAllocator.hpp"
#include "ECS/RendererECS.hpp"
#include "Render/Transform.hpp"
#include "VkSDL.h"
#include "vku/Init.h"
#include "vku/Pipeline.h"

vku::VkPipelineData& axm::Renderer::CreateRasterPipeline(Shader&                 shader,
                                                         vku::VertexDescription  vert,
                                                         vku::RasterizationState rasterState,
                                                         DynArray<VkFormat>      attachmentFormats)
{
	PROFILE_SCOPE()
	// TODO: Add default extent for dynamic pipelines.
	p_Pipelines.push_back(vku::pipelines::CreateDynamicRasterPipeline(GetGPU().VK(),
	                                                                  shader.m_Program,
	                                                                  vert,
	                                                                  rasterState,
	                                                                  VkExtent2D{1920, 1080},
	                                                                  attachmentFormats.data(),
	                                                                  static_cast<u32>(attachmentFormats.size())));
	return p_Pipelines.back();
}

vku::Material& axm::Renderer::CreateMaterial(Shader& shader)
{
	PROFILE_SCOPE()
	p_Materials.push_back(vku::Material::Create(GetGPU().VK(), shader.m_Program));
	return p_Materials.back();
}
axm::Viewport& axm::Renderer::GetViewport(const size_t idx)
{
	AXM_ASSERT(idx <= p_Viewports.size(), "Index is greater than the number of active viewports");
	return p_Viewports[idx];
}

axm::Viewport axm::Renderer::CreateSwapchainViewport() const
{
	i32 w, h;
	SDL_GetWindowSize(m_Window.m_Window, &w, &h);

	aml::Float2 dim = {CAST(w, f32), CAST(h, f32)};

	return Viewport{.m_Dimensions = dim};
}
axm::Renderer::Renderer(Window& window, GPU* gpu) : m_GPU(gpu), m_Window(window)
{
	p_Viewports.push_back(CreateSwapchainViewport());
}
bool axm::Renderer::Initialize()
{
	PROFILE_SCOPE()
	if (m_GPU)
	{
		return true;
	}
	vku::Unique<vku::VkState> vk =
	        vku::init::CreateOwned<vku::VkSDL, MimallocAllocator>("AXIOM", 1920, 1080, false, true);
	m_GPU = MakeUnique<GPU>(std::move(vk));
	return m_GPU != nullptr;
}

axm::Renderer::~Renderer()
{
	Shutdown();
}

void axm::Renderer::Shutdown()
{
	PROFILE_SCOPE()
	p_Pipelines.clear();
	p_Materials.clear();
	m_GPU.reset();
}

void axm::Renderer::Render(const Scene& scene)
{
	(void) scene;
}

axm::GPU& axm::Renderer::GetGPU()
{
	PROFILE_SCOPE()
	return *m_GPU;
}

const axm::GPU& axm::Renderer::GetGPU() const
{
	PROFILE_SCOPE()
	return *m_GPU;
}

vku::VkState& axm::Renderer::VK()
{
	PROFILE_SCOPE()
	return m_GPU->VK();
}

const vku::VkState& axm::Renderer::VK() const
{
	PROFILE_SCOPE()
	return m_GPU->VK();
}
