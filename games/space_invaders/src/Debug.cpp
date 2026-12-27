#include "Debug.hpp"

void SpaceInvaders::Debug::DebugImGui(Game& game, axm::FlyCamController& flyCamController)
{
	profiler::ProfilerImGuiWindow(game.m_Engine);

	static char debug_text[512] = {0};
	if (ImGui::Begin("Example (Forward)"))
	{
		ImGuiEx::CameraEdit(game.m_Cam);
		ImGuiEx::FlyCamControllerEdit(flyCamController);
		ImGui::InputText("Some Textbox", &debug_text[0], 512);

		ImGuiEx::CheckboxFlags("Enable FlyCam", &game.m_DebugState, Game::DebugState::EnableDebugFlyCam);
		ImGuiEx::CheckboxFlags("Enable ImGui Overlay", &game.m_DebugState, Game::DebugState::EnableImGuiOverlay);
	}
	ImGui::End();
}
