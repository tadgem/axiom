#include "Game.hpp"

#include "Axiom.hpp"
void SpaceInvaders::Player::UpdatePlayerMovementInput(f32 deltaTime, const axm::Input& input)
{
	using namespace axm;
	static constexpr f32 PLAYER_MOVE_SPEED_METERS    = 30.0f;
	static constexpr f32 PLAYER_MOVE_BOUNDS_METERS_X = 55.0f;

	if (input.IsKeyDown(Keycode::LEFT) || input.IsKeyDown(Keycode::A))
	{
		m_Obj.m_Drawable.m_Transform.m_Position += aml::Vec3(-PLAYER_MOVE_SPEED_METERS * deltaTime, 0.0f, 0.0f);
	}
	else if (input.IsKeyDown(Keycode::RIGHT) || input.IsKeyDown(Keycode::D))
	{
		m_Obj.m_Drawable.m_Transform.m_Position += aml::Vec3(PLAYER_MOVE_SPEED_METERS * deltaTime, 0.0f, 0.0f);
	}

	m_Obj.m_Drawable.m_Transform.m_Position =
	        JPH::Vec3::sClamp(m_Obj.m_Drawable.m_Transform.m_Position,
			                  JPH::Vec3(-PLAYER_MOVE_BOUNDS_METERS_X, -100.0f, -100.0f),
			                  JPH::Vec3(PLAYER_MOVE_BOUNDS_METERS_X, 100.0f, 100.0f));
}

SpaceInvaders::Drawable SpaceInvaders::Drawable::Default = {.m_TextureAsset = AssetHandle::BAD,
                                                            .m_Texture      = nullptr,
                                                            .m_Mesh         = {},
                                                            .m_Material     = {},
                                                            .m_Transform    = {}};

void                    SpaceInvaders::Game::Free()
{
	m_Engine.m_Renderer.m_GPU->Free();
	for (auto& drawable : m_Drawables)
	{
		drawable.m_Material.Free(m_Engine.m_Renderer.m_GPU->m_VK);
	}

	m_Pipeline.Free(m_Engine.m_Renderer.m_GPU->m_VK);
	m_Shader.Free(m_Engine.m_Renderer.m_GPU->m_VK);
}

SpaceInvaders::GameObject SpaceInvaders::Game::CreateModelObject(ModelAsset* model)
{
	if (!model)
	{
		AXM_LOG_ERROR("Failed to create model object");
		return GameObject(Drawable::Default, aml::Sphere{}, 100, 1.0f);
	}

	m_Drawables.emplace_back(CreateDrawable(m_Engine.m_Renderer.m_GPU->m_VK, m_Shader.m_Program, model));

	return GameObject(m_Drawables.back(), aml::Sphere{}, 100, 1.0f);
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
	AXM_LOG_INFO("Init took {} ms", msInitTime);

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
