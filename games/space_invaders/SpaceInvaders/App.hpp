#pragma once
#include "GameState.hpp"

namespace SpaceInvaders
{
	struct Game
	{
		AxiomEngine			m_Engine;
		SpaceInvadersFSM	m_GameFSM;
		Camera				m_Cam;

		FlyCamController	m_DebugFlyCam;
	};
}