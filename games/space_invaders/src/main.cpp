#include "Debug.hpp"
#include "Game.hpp"

AXM_OVERRIDE_GLOBAL_NEW()

using namespace axm;
using namespace SpaceInvaders;

int main()
{
	Game          game = CreateGame();

	vku::VkState& vk   = game.m_Engine.m_Renderer.m_GPU->m_VK;

	AssetHandle   enemyUfoBronzeHandle =
	        game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOBronze.glb", AssetType::Model);
	AssetHandle enemyUfoSilverHandle =
	        game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOSilver.glb", AssetType::Model);
	AssetHandle enemyUfoGoldHandle =
	        game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/EnemyUFOGold.glb", AssetType::Model);
	AssetHandle playerHandle =
	        game.m_Engine.m_AssetManager.LoadAsset("/models/space_invaders/PlayerShip.glb", AssetType::Model);

	FlyCamController flyCamController = FlyCamController(game.m_Engine.m_Input, game.m_Engine.m_Window);
	auto             cam_pos          = aml::Vec3(0.0f, 21.205, 80.0f);
	auto             cam_rot          = aml::Vec3(0.0f, 0.0f, 0.0f);

	game.m_Engine.m_AssetManager.WaitAllAssets();
	AXM_LOG_INFO("All assets loaded")
	AXM_LOG_INFO("Initializing scene")

	ModelAsset* enemyUfoBronzeAsset = game.m_Engine.m_AssetManager.GetAsset<ModelAsset>(enemyUfoBronzeHandle);
	ModelAsset* enemyUfoSilverAsset = game.m_Engine.m_AssetManager.GetAsset<ModelAsset>(enemyUfoSilverHandle);
	ModelAsset* enemyUfoGoldAsset   = game.m_Engine.m_AssetManager.GetAsset<ModelAsset>(enemyUfoGoldHandle);
	ModelAsset* playerAsset         = game.m_Engine.m_AssetManager.GetAsset<ModelAsset>(playerHandle);

	GameObject  playerGameObject    = game.CreateModelObject(playerAsset);

	playerGameObject.m_Drawable.m_Transform.m_Position = aml::Vec3(0.0f, 0.0f, 0.0);
	playerGameObject.m_Drawable.m_Transform.m_Euler    = aml::Vec3(90.0f, 0.0f, 0.0);

	Player* player                                     = AXM_NEW(Player, playerGameObject);

	auto    create_enemy_row                           = [&](float height, ModelAsset* asset)
	{
		height += 8.0f;

		for (size_t x = 0; x < 16; ++x)
		{
			aml::Vec3  origin                                 = aml::Vec3(-55.5f, height, 0.0f);

			aml::Vec3  spawnPosition                          = origin + aml::Vec3(7.25f * x, 0.0f, 0.0f);

			GameObject enemyGameObject                        = game.CreateModelObject(asset);

			enemyGameObject.m_Drawable.m_Transform.m_Position = spawnPosition;
			enemyGameObject.m_Drawable.m_Transform.m_Euler    = aml::Vec3(20.0f, 0.0f, 0.0f);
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

			auto viewport                   = viewports::GetFullscreenViewport(game.m_Engine.m_Window.m_Window);
			game.m_Cam.m_ViewportDimensions = viewport.m_Size;

			if (game.m_DebugState & Game::DebugState::EnableDebugFlyCam)
			{
				flyCamController.Update(game.m_Cam, CAST(game.m_Engine.m_DeltaTime, f32));
			}
			else
			{
				game.m_Cam.m_Transform.m_Position = cam_pos;
				game.m_Cam.m_Transform.m_Euler    = cam_rot;
			}

			if (!(game.m_DebugState & Game::DebugState::EnableDebugFlyCam))
			{
				player->UpdatePlayerMovementInput(CAST(game.m_Engine.m_DeltaTime, f32), game.m_Engine.m_Input);
			}

			for (auto& drawable : game.m_Drawables)
			{
				const auto& pos = drawable.m_Transform.m_Position;
				Im3d::DrawSphere(Im3d::Vec3(pos.GetX(), pos.GetY(), pos.GetZ()), 3.0f);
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

				        for (auto& drawable : game.m_Drawables)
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

				        GPU* gpu = game.m_Engine.m_Renderer.m_GPU.get();
				        nvgEndFrame(nvg);
				        Im3d::EndFrame();
				        aml::Mat44 viewProj = game.m_Cam.GetViewProjectionMatrix();
				        vku::DrawIm3d(vk,
						              cmd,
						              frame,
						              gpu->m_VkIm3d,
						              gpu->m_SwapchainIm3dViewState,
						              &viewProj(0, 0),
						              width,
						              height,
						              true);
				        vkCmdEndRenderPass(cmd);
			        });
		}

		if (game.m_DebugState & Game::DebugState::EnableImGuiOverlay)
		{
			Debug::DebugImGui(game, flyCamController);
		}

		game.m_Engine.PostFrame();
	}

	AXM_LOG_INFO("Engine no longer running")

	game.Free();
}
