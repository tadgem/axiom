#pragma once
#include "GameState.hpp"

namespace SpaceInvaders
{
	struct Game
	{
		AxiomEngine			m_Engine;
		SpaceInvadersFSM	m_GameFSM;
		Camera				m_Cam;

		Shader				m_Shader;
		vku::VkPipelineData m_Pipeline;


		FlyCamController	m_DebugFlyCam;

		void Free()
		{
			m_Pipeline.Free(m_Engine.m_Renderer.m_GPU->m_VK);
			m_Shader.Free(m_Engine.m_Renderer.m_GPU->m_VK);
		}
	};

	inline Game CreateGame()
	{
		const Timer initTimer = {};

		AxiomEngine init      = AxiomEngine::Init();
		AXM_ASSERT(init.m_OK, "Failed to start AXIOM");

		vku::VkState& vk      = init.m_Renderer.m_GPU->m_VK;
		vku::VertexDescription  vertDesc = vertex::PosNormalUV::GetVertexDescription(vk);

		Shader                  main_shader(vk, "resources/shaders/cube.vert", "resources/shaders/cube.frag");

		vku::RasterizationState rasterState = vku::defaults::DefaultRasterState;
		vku::VkPipelineData     pipeline    = pipeline::CreateRasterPipeline(
				vk, main_shader, vertDesc, rasterState, vk.m_SwapchainImageRenderPass, vk.m_SwapChainImageExtent, 1);

		SpaceInvadersFSM fsm = GetFSM();

		const f64 msInitTime = initTimer.ElapsedMillisecondsF();
		AXM_LOG("Init took {} ms", msInitTime);

		return Game {
			.m_Engine = std::move(init),
			.m_GameFSM = fsm,
			.m_Cam = {},
			.m_Shader = main_shader,
			.m_Pipeline = pipeline,
			.m_DebugFlyCam = FlyCamController(init.m_Input, init.m_Window)
		};
	}


}