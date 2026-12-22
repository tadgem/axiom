#pragma once
#include "Render/Camera.hpp"
#include "Render/Transform.hpp"
#include "imgui.h"

namespace axm::ImGuiEx
{
bool TransformEdit(Transform& trans);

bool CameraEdit(Camera& cam);

bool FlyCamControllerEdit(FlyCamController& controller);

template <typename E>
bool CheckboxFlags(const char* label, E* currentValue, E option)
{
	u32* cv       = RECAST(currentValue, u32*);
	u32  opt      = CAST(option, u32);

	bool v        = ImGui::CheckboxFlags(label, cv, opt);

	*currentValue = CAST(*cv, E);
	return v;
}

}  // namespace axm::ImGuiEx
