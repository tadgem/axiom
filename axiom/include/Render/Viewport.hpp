#pragma once
#include "../Core/Maths.hpp"
#include "SDL3/SDL_video.h"

namespace axm
{
enum class ProjectionType
{
	None,
	Perspective,
	Orthographic,
};

struct Viewport
{
	aml::Float2    m_Dimensions;
	aml::Float2    m_ClipPlanes;
	f32            m_FovDegrees;
	ProjectionType m_ProjectionType;
	aml::Mat44     m_Projection;
	aml::Mat44     m_View;
};

namespace viewports
{
	Viewport GetFullscreenViewport(SDL_Window* window);
}
}  // namespace axm
