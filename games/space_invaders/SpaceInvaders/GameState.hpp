#pragma once
#include "Axiom.hpp"

namespace SpaceInvaders
{
	using namespace axm;
	enum class Trigger
	{
		None,
		Start,
		Die
	};

	enum class GameState
	{
		MainMenu,
		Game,
		GameOver
	};

	using SpaceInvadersFSM = FSM<GameState, Trigger>;

	// temp

	Trigger MenuUpdate()
	{
		ImGui::Text("Main Menu");
		return Trigger::None;
	}

	Trigger GameUpdate()
	{
		ImGui::Text("Game");
		return Trigger::None;
	}

	Trigger GameOverUpdate()
	{
		ImGui::Text("Game Over");
		return Trigger::None;
	}



	SpaceInvadersFSM GetFSM()
	{
		SpaceInvadersFSM gameFSM(GameState::MainMenu);
		gameFSM.AddState(GameState::MainMenu, MenuUpdate);
		gameFSM.AddState(GameState::Game, GameUpdate);
		gameFSM.AddState(GameState::GameOver, GameOverUpdate);

		gameFSM.AddTrigger(GameState::MainMenu, Trigger::Start, GameState::Game);
		gameFSM.AddTrigger(GameState::Game, Trigger::Die, GameState::GameOver);
		gameFSM.AddTrigger(GameState::GameOver, Trigger::Start, GameState::MainMenu);

		return gameFSM;
	}
}