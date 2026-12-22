#include "App.hpp"

SpaceInvaders::Drawable SpaceInvaders::Drawable::Default = {.m_TextureAsset = AssetHandle::BAD,
                                                            .m_Texture      = nullptr,
                                                            .m_Mesh         = {},
                                                            .m_Material     = {},
                                                            .m_Transform    = {}};

void                    SpaceInvaders::Game::Free()
{
	for (auto& drawable : m_Drawables)
	{
		drawable.m_Material.Free(m_Engine.m_Renderer.m_GPU->m_VK);
	}

	m_Pipeline.Free(m_Engine.m_Renderer.m_GPU->m_VK);
	m_Shader.Free(m_Engine.m_Renderer.m_GPU->m_VK);
}

SpaceInvaders::Game SpaceInvaders::CreateGame()
{
	const Timer initTimer = {};

	AxiomEngine init      = AxiomEngine::Init();
	AXM_ASSERT(init.m_OK, "Failed to start AXIOM");

	vku::VkState&           vk       = init.m_Renderer.m_GPU->m_VK;
	vku::VertexDescription  vertDesc = vertex::PosNormalUV::GetVertexDescription(vk);

	Shader                  main_shader(vk, "resources/shaders/cube.vert", "resources/shaders/cube.frag");

	vku::RasterizationState rasterState = vku::defaults::DefaultRasterState;
	vku::VkPipelineData     pipeline    = pipeline::CreateRasterPipeline(
	        vk, main_shader, vertDesc, rasterState, vk.m_SwapchainImageRenderPass, vk.m_SwapChainImageExtent, 1);

	const f64 msInitTime = initTimer.ElapsedMillisecondsF();
	AXM_LOG("Init took {} ms", msInitTime);

	DynArray<Drawable> drawables = {};
	drawables.reserve(256);
	return Game{.m_Engine    = std::move(init),
	            .m_Cam       = {},
	            .m_Shader    = main_shader,
	            .m_Pipeline  = pipeline,
	            .m_Drawables = std::move(drawables)};
}

SpaceInvaders::Drawable SpaceInvaders::CreateDrawable(vku::VkState&       vk,
                                                      vku::ShaderProgram& shader,
                                                      const ModelAsset*   model)
{
	AXM_ASSERT(model->m_Data.m_Meshes.size() == 1, "create_drawable : Model must contain a single mesh.");

	auto     meshData = model->m_Data.m_Meshes[0];

	Drawable drawable;
	drawable.m_Mesh = meshData.m_Mesh;
	if (meshData.m_MaterialIndex < model->m_Data.m_Materials.size() &&
	    model->m_Data.m_Materials[meshData.m_MaterialIndex].m_TextureMaps.size() > TextureMapType::Albedo)
	{
		drawable.m_TextureAsset =
		        model->m_Data.m_Materials[meshData.m_MaterialIndex].m_TextureMaps[TextureMapType::Albedo].m_Handle;
	}

	drawable.m_Material = vku::Material::Create(vk, shader);
	drawable.m_Material.CreateBuffer(vk, 0, 0);

	return drawable;
}
