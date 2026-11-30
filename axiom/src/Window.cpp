#include "Core/Window.hpp"

#include "Core/Profile.hpp"

bool axm::Window::GrabCursor() const
{
	PROFILE_SCOPE()
	bool ok = SDL_SetWindowRelativeMouseMode(m_Window, true);
	ok &= SDL_HideCursor();
	return ok;
}

bool axm::Window::ReleaseCursor() const
{
	PROFILE_SCOPE()
	bool ok = SDL_SetWindowRelativeMouseMode(m_Window, false);
	ok &= SDL_ShowCursor();
	return ok;
}
