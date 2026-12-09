
#include "Axiom.hpp"
#include "SpaceInvaders.hpp"
#include "SpaceInvaders/App.hpp"

static constexpr bool ENABLE_MEMORY_LOGGING = false;
static constexpr bool ENABLE_ASSERTIONS     = false;

AXM_OVERRIDE_GLOBAL_NEW(ENABLE_MEMORY_LOGGING, ENABLE_ASSERTIONS)

using namespace axm;

// TODO: Have a compiler flag to ensure we don't include debug code for release
struct Debug
{
	bool m_FlyCamEnabled = false;
};

class GameCamController
{
public:
	GameCamController(const aml::Vec3& m_position, const aml::Vec3& m_rotation)
	    : m_Position(m_position), m_Euler(m_rotation)
	{}

	// TODO: Add support to cut between different cameras and animate them over time
	void Update(Camera& cam, f32 deltaTime)
	{
		cam.m_Transform.m_Position = m_Position;
		cam.m_Transform.m_Euler    = m_Euler;
	}

private:
	aml::Vec3 m_Position = aml::Vec3::sZero();
	aml::Vec3 m_Euler    = aml::Vec3::sZero();
};

SpaceInvaders::Player* g_playerPtr = nullptr;

int                    main()
{
	SpaceInvaders::Game game = SpaceInvaders::CreateGame();

	Debug               debug;

	vku::VkState&       vk        = game.m_Engine.m_Renderer.m_GPU->m_VK;

	auto                drawables = DynArray<SpaceInvaders::Drawable>{};
	drawables.reserve(
	        256);  // TODO: Have a max num drawables in the array? Or make it possible for the array to resize without pointers losing reference to it.

	auto create_drawable = [&](const ModelAsset* model) -> SpaceInvaders::Drawable*
	{
		AXM_ASSERT(model->m_Data.m_Meshes.size() == 1, "create_drawable : Model must contain a single mesh.");

		auto                    meshData = model->m_Data.m_Meshes[0];

		SpaceInvaders::Drawable drawable;
		drawable.m_Mesh = meshData.m_Mesh;
		if (meshData.m_MaterialIndex < model->m_Data.m_Materials.size() &&
		    model->m_Data.m_Materials[meshData.m_MaterialIndex].m_TextureMaps.size() > TextureMapType::Diffuse)
		{
			drawable.m_TextureAsset =
			        model->m_Data.m_Materials[meshData.m_MaterialIndex].m_TextureMaps[TextureMapType::Diffuse].m_Handle;
		}

		drawable.m_Material = vku::Material::Create(vk, game.m_Shader.m_Program);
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

		AXM_LOG("Handling asset load. Path: {}, Type: {}",
		        asset->m_Path.string(),
		        CAST(asset->m_Handle.m_AssetType, i64));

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

	Asset* enemyUfoBronzeAsset = nullptr;
	Asset* enemyUfoSilverAsset = nullptr;
	Asset* enemyUfoGoldAsset   = nullptr;
	Asset* playerAsset         = nullptr;

	game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOBronze.glb",
	                                       AssetType::Model,
	                                       [&](Asset* asset)
	                                       {
		                                       AXM_LOG("Bronze UFO Asset Loaded");
		                                       enemyUfoBronzeAsset = asset;
	                                       });
	game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOSilver.glb",
	                                       AssetType::Model,
	                                       [&](Asset* asset)
	                                       {
		                                       AXM_LOG("Silver UFO Asset Loaded");
		                                       enemyUfoSilverAsset = asset;
	                                       });
	game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOGold.glb",
	                                       AssetType::Model,
	                                       [&](Asset* asset)
	                                       {
		                                       AXM_LOG("Gold UFO Asset Loaded");
		                                       enemyUfoGoldAsset = asset;
	                                       });
	game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/PlayerShip.glb",
	                                       AssetType::Model,
	                                       [&](Asset* asset)
	                                       {
		                                       AXM_LOG("Player Asset Loaded");
		                                       playerAsset = asset;
	                                       });

	FlyCamController  flyCamController = FlyCamController(game.m_Engine.m_Input, game.m_Engine.m_Window);
	GameCamController gameCamController =
	        GameCamController(aml::Vec3(0.0f, 21.205, 80.0f), aml::Vec3(0.0f, 0.0f, 0.0f));

	AXM_LOG("Waiting for all assets to load")
	game.m_Engine.m_AssetManager.WaitAllAssets();
	AXM_LOG("All assets loaded")

	AXM_LOG("Initializing scene")

	DynArray<SpaceInvaders::GameObject*> gameObjects = {};
	gameObjects.reserve(128);

	SpaceInvaders::GameObject* playerGameObject          = create_game_object(playerAsset);

	playerGameObject->m_Drawable->m_Transform.m_Position = aml::Vec3(0.0f, 0.0f, 0.0);
	playerGameObject->m_Drawable->m_Transform.m_Euler    = aml::Vec3(90.0f, 0.0f, 0.0);

	g_playerPtr                                          = CAST(playerGameObject, SpaceInvaders::Player*);

	gameObjects.push_back(playerGameObject);

	auto create_enemy_row = [&](float height, Asset* asset)
	{
		height += 8.0f;

		for (size_t x = 0; x < 16; ++x)
		{
			aml::Vec3                  origin                   = aml::Vec3(-55.5f, height, 0.0f);

			aml::Vec3                  spawnPosition            = origin + aml::Vec3(7.25f * x, 0.0f, 0.0f);

			SpaceInvaders::GameObject* enemyGameObject          = create_game_object(asset);

			enemyGameObject->m_Drawable->m_Transform.m_Position = spawnPosition;
			enemyGameObject->m_Drawable->m_Transform.m_Euler    = aml::Vec3(20.0f, 0.0f, 0.0f);

			gameObjects.push_back(enemyGameObject);
		}
	};

	create_enemy_row(4.0f, enemyUfoBronzeAsset);
	create_enemy_row(8.0f, enemyUfoBronzeAsset);
	create_enemy_row(12.0f, enemyUfoSilverAsset);
	create_enemy_row(16.0f, enemyUfoSilverAsset);
	create_enemy_row(20.0f, enemyUfoGoldAsset);

	while (game.m_Engine.m_Running)
	{
		if (game.m_Engine.PreFrame())
		{
			auto viewport                   = viewports::GetFullscreenViewport(game.m_Engine.m_Window.m_Window);
			game.m_Cam.m_ViewportDimensions = viewport.m_Size;

			if (debug.m_FlyCamEnabled)
			{
				flyCamController.Update(game.m_Cam, CAST(game.m_Engine.m_DeltaTime, f32));
			}
			else
			{
				gameCamController.Update(game.m_Cam, CAST(game.m_Engine.m_DeltaTime, f32));
			}

			if (!debug.m_FlyCamEnabled)
			{
				g_playerPtr->UpdatePlayerMovementInput(CAST(game.m_Engine.m_DeltaTime, f32), game.m_Engine.m_Input);
			}

			for (auto& drawable : drawables)
			{
				if (drawable.m_Texture == nullptr && drawable.m_TextureAsset != AssetHandle::BAD)
				{
					if (const auto asset = game.m_Engine.m_AssetManager.GetAsset(drawable.m_TextureAsset))
					{
						drawable.m_Texture = &dynamic_cast<TextureAsset*>(asset)->m_Data;
					}
				}

				drawable.m_Material.SetBuffer(vk.m_CurrentFrameIndex, 0, 0, GetMVP(drawable.m_Transform, game.m_Cam));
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

				        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, game.m_Pipeline.m_Pipeline);

				        for (auto& drawable : drawables)
				        {
					        vkCmdBindDescriptorSets(cmd,
					                                VK_PIPELINE_BIND_POINT_GRAPHICS,
					                                game.m_Pipeline.m_PipelineLayout,
					                                0,
					                                1,
					                                &drawable.m_Material.m_DescriptorSets[0].m_Sets[frame],
					                                0,
					                                nullptr);
					        meshes::DrawMesh(viewport, drawable.m_Mesh, cmd);
				        }

				        auto      nvg     = game.m_Engine.m_Renderer.m_GPU->m_VK.m_NanoVG;
				        const f32 width   = CAST(game.m_Engine.m_Window.m_Width, f32);
				        const f32 height  = CAST(game.m_Engine.m_Window.m_Height, f32);

				        NVGpaint  bgPaint = nvgRadialGradient(nvg,
                                                             width * 0.5f,
                                                             height * 0.5f,
                                                             width * 0.2f,
                                                             width * 0.7f,
                                                             nvgRGBA(25, 30, 44, 128),
                                                             nvgRGBA(10, 12, 18, 128));

				        nvgBeginPath(nvg);
				        nvgRoundedRect(nvg, width / 2.0, height / 2.0, 200, 200, 3.0f);
				        nvgFillPaint(nvg, bgPaint);
				        nvgFill(nvg);
				        nvgEndFrame(nvg);

				        vkCmdEndRenderPass(cmd);
			        });
		}

		profiler::ProfilerImGuiWindow(game.m_Engine);

		static char debug_text[512] = {0};
		if (ImGui::Begin("Example (Forward)"))
		{
			ImGuiEx::CameraEdit(game.m_Cam);
			ImGuiEx::FlyCamControllerEdit(flyCamController);
			ImGui::InputText("Some Textbox", &debug_text[0], 512);
			ImGui::Checkbox("Enable FlyCam", &debug.m_FlyCamEnabled);
		}
		ImGui::End();

		if (ImGui::Begin("FSM Test"))
		{
			if (ImGui::Button("Start"))
			{
				game.m_GameFSM.ExternalTrigger(SpaceInvaders::Trigger::Start);
			}
			ImGui::SameLine();
			if (ImGui::Button("Die"))
			{
				game.m_GameFSM.ExternalTrigger(SpaceInvaders::Trigger::Die);
			}
			ImGui::Separator();
			game.m_GameFSM.Update();
		}
		ImGui::End();

		game.m_Engine.PostFrame();
	}

	AXM_LOG("Engine no longer running")

	for (auto& drawable : drawables)
	{
		drawable.m_Material.Free(game.m_Engine.m_Renderer.m_GPU->m_VK);
	}
	drawables.clear();
	game.Free();
}
