#pragma once
#include "Assets/AssetManager.hpp"
#include "Core/Input.hpp"
#include "Core/STL.hpp"
#include "Core/Timer.hpp"
#include "Core/Window.hpp"
#include "ECS/Dispatcher.hpp"
#include "Render/Renderer.hpp"
#include "SDL3/SDL.h"
#include "imgui.h"
#include "vfspp/NativeFileSystem.hpp"
#include "vfspp/VirtualFileSystem.hpp"
namespace axm
{
class AxiomEngine
{
public:
	bool                             m_OK      = false;
	bool                             m_Running = true;
	Timer                            m_FrameTimer;
	f64                              m_FrameTime = 0.0;
	f64                              m_DeltaTime = 0.0;

	Unique<vfspp::VirtualFileSystem> m_FileSystem;
	AssetManager                     m_AssetManager;
	ECSDispatcher                    m_ECS;
	DynArray<Scene>                  m_Scenes;
	Window                           m_Window;
	axm::Renderer                    m_Renderer;
	Input                            m_Input;

	bool                             m_Quit = false;

	static AxiomEngine               BAD();
	static AxiomEngine               Init();

	~AxiomEngine();

	NO_DISCARD axm::Renderer& Renderer();
	NO_DISCARD const axm::Renderer& Renderer() const;
	NO_DISCARD axm::GPU& GPU();
	NO_DISCARD const axm::GPU& GPU() const;
	NO_DISCARD vku::VkState& VK();
	NO_DISCARD const vku::VkState& VK() const;
	NO_DISCARD AssetManager&       Assets();
	NO_DISCARD const AssetManager& Assets() const;
	NO_DISCARD Input&              GetInput();
	NO_DISCARD bool                Running() const;
	NO_DISCARD Window&             GetWindow();

	// Move-only: owns the vku::VkState (and thus the Vulkan device).
	AxiomEngine();
	AxiomEngine(const AxiomEngine&)                   = delete;
	AxiomEngine& operator=(const AxiomEngine&)        = delete;
	AxiomEngine(AxiomEngine&&) noexcept               = default;
	AxiomEngine&    operator=(AxiomEngine&&) noexcept = default;

	void            Quit();
	NO_DISCARD bool PreFrame();
	void            PostFrame();
	void            OnWindowResized(SDL_Event& ev);

private:
	bool InitializeRenderer();
	bool InitializeWindow();
	bool InitializeUI();
	bool InitializeFileSystem();
	void RegisterDefaults();
};

}  // namespace axm
