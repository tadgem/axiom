#pragma once
#include "Core/Window.hpp"
#include "ECS/ECS.hpp"
#include "Render/GPU.hpp"
#include "Render/Shader.hpp"
#include "Viewport.hpp"

namespace axm
{
class Renderer
{
private:
	DynArray<vku::Material>       p_Materials;
	DynArray<vku::VkPipelineData> p_Pipelines;
	DynArray<Viewport>            p_Viewports;

	Viewport                      CreateSwapchainViewport() const;

public:
	Unique<GPU> m_GPU;
	Window&     m_Window;

	Renderer(Window& window, GPU* gpu);
	NO_DISCARD bool Initialize();
	Renderer(const Renderer&)                = delete;
	Renderer& operator=(const Renderer&)     = delete;
	Renderer(Renderer&&) noexcept            = delete;
	Renderer& operator=(Renderer&&) noexcept = delete;
	~Renderer();

	void                  Shutdown();
	void                  Render(const Scene& scene);

	NO_DISCARD GPU&       GetGPU();
	NO_DISCARD const GPU& GetGPU() const;
	NO_DISCARD vku::VkState& VK();
	NO_DISCARD const vku::VkState& VK() const;

	vku::VkPipelineData&           CreateRasterPipeline(Shader&                 shader,
	                                                    vku::VertexDescription  vert,
	                                                    vku::RasterizationState rasterState,
	                                                    DynArray<VkFormat>      attachmentFormats);

	vku::Material&                 CreateMaterial(Shader& shader);

	Viewport&                      GetViewport(size_t idx = 0);
};
}  // namespace axm
