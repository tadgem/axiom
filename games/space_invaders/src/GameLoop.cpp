#include "Debug.hpp"
#include "Game.hpp"
#include "volk.h"

using namespace axm;

void SpaceInvaders::Game::Run()
{
	FlyCamController flyCamController(m_Engine.GetInput(), m_Engine.GetWindow());
	const aml::Vec3  cam_pos(0.0f, 21.205f, 80.0f);
	const aml::Vec3  cam_rot(0.0f, 0.0f, 0.0f);

	while (m_Engine.Running())
	{
		if (m_Engine.PreFrame())
		{
			auto      nvg     = m_Engine.GetGPU().NanoVG().Context();
			const f32 width   = CAST(m_Engine.GetWindow().m_Width, f32);
			const f32 height  = CAST(m_Engine.GetWindow().m_Height, f32);

			NVGpaint  bgPaint = nvgRadialGradient(nvg,
			                                      width * 0.5f,
			                                      height * 0.5f,
			                                      width * 0.2f,
			                                      width * 0.7f,
			                                      nvgRGBA(25, 30, 44, 128),
			                                      nvgRGBA(10, 12, 18, 128));
			nvgBeginPath(nvg);
			nvgRoundedRect(nvg, width / 2.0f, height / 2.0f, 200.0f, 200.0f, 3.0f);
			nvgFillPaint(nvg, bgPaint);
			nvgFill(nvg);

			auto viewport              = viewports::GetFullscreenViewport(m_Engine.GetWindow().m_Window);
			m_Cam.m_ViewportDimensions = viewport.m_Dimensions;

			if (m_DebugState & EnableDebugFlyCam)
			{
				flyCamController.Update(m_Cam, CAST(m_Engine.m_DeltaTime, f32));
			}
			else
			{
				m_Cam.m_Transform.m_Position = cam_pos;
				m_Cam.m_Transform.m_Euler    = cam_rot;
			}

			if (!(m_DebugState & EnableDebugFlyCam) && m_Player)
			{
				m_Player->UpdatePlayerMovementInput(CAST(m_Engine.m_DeltaTime, f32), m_Engine.GetInput());
			}

			vku::VkState& vk = m_Engine.GetVK();
			for (auto& drawable : m_Drawables)
			{
				const auto& pos = drawable.m_Transform.m_Position;
				Im3d::DrawSphere(Im3d::Vec3(pos.GetX(), pos.GetY(), pos.GetZ()), 3.0f);
				if (drawable.m_Texture == nullptr && drawable.m_TextureAsset != AssetHandle::BAD)
				{
					if (const auto asset = m_Engine.GetAssetManager().GetAsset(drawable.m_TextureAsset))
					{
						drawable.m_Texture = &dynamic_cast<TextureAsset*>(asset)->m_Data;
					}
				}

				drawable.m_Material.SetBuffer(vk.m_CurrentFrameIndex, 0, 0, GetMVP(drawable.m_Transform, m_Cam));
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
				        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline.m_Pipeline);

				        for (auto& drawable : m_Drawables)
				        {
					        vkCmdBindDescriptorSets(cmd,
							                        VK_PIPELINE_BIND_POINT_GRAPHICS,
							                        m_Pipeline.m_PipelineLayout,
							                        0,
							                        1,
							                        &drawable.m_Material.m_DescriptorSets[0].m_Sets[frame],
							                        0,
							                        nullptr);
					        meshes::DrawMesh(viewport, *drawable.m_Mesh, cmd);
				        }

				        m_Engine.GetGPU().NanoVG().EndFrame();
				        m_Engine.GetGPU().Im3d().EndFrame();
				        aml::Mat44 viewProj = m_Cam.GetViewProjectionMatrix();
				        m_Engine.GetGPU().Im3d().Draw(cmd,
						                              frame,
						                              &viewProj(0, 0),
						                              m_Engine.GetWindow().m_Width,
						                              m_Engine.GetWindow().m_Height,
						                              true);
				        vkCmdEndRenderPass(cmd);
			        });
		}

		if (m_DebugState & EnableImGuiOverlay)
		{
			Debug::DebugImGui(*this, flyCamController);
		}

		m_Engine.PostFrame();
	}

	AXM_LOG_INFO("Engine no longer running")
}
