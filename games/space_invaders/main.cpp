
#include "Axiom.hpp"
#include "SpaceInvaders.hpp"
#include "SpaceInvaders/App.hpp"

static constexpr bool ENABLE_MEMORY_LOGGING = false;
static constexpr bool ENABLE_ASSERTIONS = false;

AXM_OVERRIDE_GLOBAL_NEW(ENABLE_MEMORY_LOGGING, ENABLE_ASSERTIONS)

using namespace axm;

static Camera     g_Cam;

static SpaceInvaders::GameObject* g_playerGameObjectPtr;
static SpaceInvaders::GameObject* g_enemyUfoBronzeGameObjectPtr;
static SpaceInvaders::GameObject* g_enemyUfoSilverGameObjectPtr;
static SpaceInvaders::GameObject* g_enemyUfoGoldGameObjectPtr;

static aml::Mat44 GetMVP(const Transform& trans, const Camera& cam)
{
	return cam.GetViewProjectionMatrix() * trans.GetModelMatrix();
}

int main()
{
	const Timer initTimer = {};

	AxiomEngine init      = AxiomEngine::Init();
	AXM_ASSERT(init.m_OK, "Failed to start AXIOM");

	vku::VkState& vk                 = init.m_Renderer.m_GPU->m_VK;

	SpaceInvaders::SpaceInvadersFSM fsm = SpaceInvaders::GetFSM();


	vku::VertexDescription  vertDesc = vertex::PosNormalUV::GetVertexDescription(vk);

	Shader                  cube(vk, "resources/shaders/cube.vert", "resources/shaders/cube.frag");

	vku::RasterizationState rasterState = vku::defaults::DefaultRasterState;
	vku::VkPipelineData     pipeline    = pipeline::CreateRasterPipeline(
            vk, cube, vertDesc, rasterState, vk.m_SwapchainImageRenderPass, vk.m_SwapChainImageExtent, 1);

	const f64 msInitTime = initTimer.ElapsedMillisecondsF();
	AXM_LOG("Init took {} ms", msInitTime);
	AXM_LOG("Starting Axiom Main Loop");

	auto drawables = DynArray<SpaceInvaders::Drawable>{};
	drawables.reserve(16);

	auto create_drawable = [&](const ModelAsset* model) -> SpaceInvaders::Drawable*
	{
		AXM_ASSERT(model->m_Data.m_Meshes.size() == 1, "create_drawable : Model must contain a single mesh.");

		auto meshData = model->m_Data.m_Meshes[0];

		SpaceInvaders::Drawable drawable;
		drawable.m_Mesh = meshData.m_Mesh;
		if (meshData.m_MaterialIndex < model->m_Data.m_Materials.size() && model->m_Data.m_Materials[meshData.m_MaterialIndex].m_TextureMaps.size() > TextureMapType::Diffuse)
		{
			drawable.m_TextureAsset = model->m_Data.m_Materials[meshData.m_MaterialIndex]
											  .m_TextureMaps[TextureMapType::Diffuse]
											  .m_Handle;
		}

		drawable.m_Material = vku::Material::Create(vk, cube.m_Program);
		drawable.m_Material.CreateBuffer(vk, 0, 0);
		drawables.push_back(std::move(drawable));

		return &drawables.back();
	};

	auto create_game_object = [&](Asset* asset) -> SpaceInvaders::GameObject*
	{
		const auto* model = dynamic_cast<ModelAsset*>(asset);

		if (!model)
		{
			AXM_LOG_ERROR("Failed to load model. Asset load type: {}", CAST(asset->m_Handle.m_AssetType, i64));
			return nullptr;
		}

		SpaceInvaders::Drawable* p_drawable = create_drawable(model);

		return SpaceInvaders::CreateGameObject(p_drawable);
	};

	auto on_loaded_generic = [&](Asset* asset)
	{
		auto try_load_model = [&]() -> bool
		{
			const auto* model = dynamic_cast<ModelAsset*>(asset);

			if (!model)
			{
				return false;
			}

			create_drawable(model);
			return true;
		};

		AXM_LOG("Handling asset load. Path: {}, Type: {}", asset->m_Path.string(), CAST(asset->m_Handle.m_AssetType, i64));

		bool success = false;

		if (asset->m_Handle.m_AssetType == AssetType::Model)
		{
			if (try_load_model())
			{
				success = true;
			}
		}
		else
		{
			AXM_LOG_ERROR("Unhandled asset load type: {}", CAST(asset->m_Handle.m_AssetType, i64));
		}

		if (success)
		{
			AXM_LOG("Asset load handling successful: {}", asset->m_Path.string());
		}
		else
		{
			AXM_LOG_ERROR("Asset load handling failed: {}", asset->m_Path.string());
		}
	};

	init.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOBronze.glb", AssetType::Model, [&](Asset* asset)
	{
		AXM_LOG("Bronze UFO Game Object Created");
		g_enemyUfoBronzeGameObjectPtr = create_game_object(asset);
	});
	init.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOSilver.glb", AssetType::Model, [&](Asset* asset)
	{
		AXM_LOG("Silver UFO Game Object Created");
		g_enemyUfoSilverGameObjectPtr = create_game_object(asset);
	});
	init.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOGold.glb", AssetType::Model, [&](Asset* asset)
	{
		AXM_LOG("Gold UFO Game Object Created");
		g_enemyUfoGoldGameObjectPtr = create_game_object(asset);
	});
	init.m_AssetManager.LoadAsset("/models/space_invaders/PlayerShip.glb", AssetType::Model, [&](Asset* asset)
	{
		AXM_LOG("Player Game Object Created");
		g_playerGameObjectPtr = create_game_object(asset);
	});

	FlyCamController controller(init.m_Input, init.m_Window);

	while (init.m_Running)
	{
		if (init.PreFrame())
		{
			auto viewport              = viewports::GetFullscreenViewport(init.m_Window.m_Window);
			g_Cam.m_ViewportDimensions = viewport.m_Size;
			controller.Update(g_Cam, CAST(init.m_DeltaTime, f32));

			for (auto& drawable : drawables)
			{
				if (drawable.m_Texture == nullptr && drawable.m_TextureAsset != AssetHandle::BAD)
				{
					if (const auto asset = init.m_AssetManager.GetAsset(drawable.m_TextureAsset))
					{
						drawable.m_Texture = &dynamic_cast<TextureAsset*>(asset)->m_Data;
					}
				}

				drawable.m_Material.SetBuffer(vk.m_CurrentFrameIndex, 0, 0, GetMVP(drawable.m_Transform, g_Cam));
				if (drawable.m_Texture)
				{
					drawable.m_Material.SetSampler(vk, "diffuse", drawable.m_Texture->m_Texture);
				}
			}

			vku::commands::RecordGraphicsCommands(
			        vk,
			        [&](VkCommandBuffer& cmd, uint32_t frame)
			        {
				        vku::render_passes::BeginSwapchainRenderPass(vk, cmd);

				        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.m_Pipeline);

				        for (auto& drawable : drawables)
				        {
					        vkCmdBindDescriptorSets(cmd,
					                                VK_PIPELINE_BIND_POINT_GRAPHICS,
					                                pipeline.m_PipelineLayout,
					                                0,
					                                1,
					                                &drawable.m_Material.m_DescriptorSets[0].m_Sets[frame],
					                                0,
					                                nullptr);
					        meshes::DrawMesh(viewport, drawable.m_Mesh, cmd);
				        }

				        auto      nvg     = init.m_Renderer.m_GPU->m_VK.m_NanoVG;
				        const f32 width   = CAST(init.m_Window.m_Width, f32);
				        const f32 height  = CAST(init.m_Window.m_Height, f32);

				        NVGpaint  bgPaint = nvgRadialGradient(nvg,
                                                             width * 0.5f,
                                                             height * 0.5f,
                                                             width * 0.2f,
                                                             width * 0.7f,
                                                             nvgRGBA(25, 30, 44, 128),
                                                             nvgRGBA(10, 12, 18, 128));

			        	nvgBeginPath(nvg);
						nvgRoundedRect(nvg, width / 2.0, height/ 2.0, 200, 200, 3.0f);
						nvgFillPaint(nvg, bgPaint);
			        	nvgFill(nvg);
				        nvgEndFrame(nvg);

				        vkCmdEndRenderPass(cmd);
			        });
		}

		profiler::ProfilerImGuiWindow(init);

		static char debug_text[512] = {0};
		if (ImGui::Begin("Example (Forward)"))
		{
			ImGuiEx::CameraEdit(g_Cam);
			ImGuiEx::FlyCamControllerEdit(controller);
			ImGui::InputText("Some Textbox", &debug_text[0], 512);
		}
		ImGui::End();

		if (ImGui::Begin("Transform Test"))
		{
			if (g_playerGameObjectPtr) {
				ImGui::SliderFloat3("Player", &g_playerGameObjectPtr->m_Drawable->m_Transform.m_Position.mF32[0], -10.0f, 10.0f);
			}
			if (g_enemyUfoBronzeGameObjectPtr) {
				ImGui::SliderFloat3("Enemy UFO Bronze", &g_enemyUfoBronzeGameObjectPtr->m_Drawable->m_Transform.m_Position.mF32[0], -10.0f, 10.0f);
			}
			if (g_enemyUfoSilverGameObjectPtr) {
				ImGui::SliderFloat3("Enemy UFO Silver", &g_enemyUfoSilverGameObjectPtr->m_Drawable->m_Transform.m_Position.mF32[0], -10.0f, 10.0f);
			}
			if (g_enemyUfoGoldGameObjectPtr) {
				ImGui::SliderFloat3("Enemy UFO Gold", &g_enemyUfoGoldGameObjectPtr->m_Drawable->m_Transform.m_Position.mF32[0], -10.0f, 10.0f);
			}

		}
		ImGui::End();
		if (ImGui::Begin("FSM Test"))
		{
			if (ImGui::Button("Start"))
			{
				fsm.ExternalTrigger(SpaceInvaders::Trigger::Start);
			}
			ImGui::SameLine();
			if (ImGui::Button("Die"))
			{
				fsm.ExternalTrigger(SpaceInvaders::Trigger::Die);
			}
			ImGui::Separator();
			fsm.Update();
		}
		ImGui::End();

		init.PostFrame();
	}
	for (auto& drawable : drawables)
	{
		drawable.m_Material.Free(init.m_Renderer.m_GPU->m_VK);
	}
	drawables.clear();
	pipeline.Free(init.m_Renderer.m_GPU->m_VK);
	cube.Free(init.m_Renderer.m_GPU->m_VK);
}
