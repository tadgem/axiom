#include "ECS/RendererECS.hpp"

#include "Core/Profile.hpp"

void axm::RendererSystem::InitSystem()
{
	PROFILE_SCOPE()
}

void axm::RendererSystem::InitScene(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::RendererSystem::Update(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::RendererSystem::Render(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::RendererSystem::CleanupScene(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::RendererSystem::Cleanup(){PROFILE_SCOPE()}

axm::json axm::RendererSystem::Serialize(const Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
	return json();
}

bool axm::RendererSystem::Deserialize(const json& json)
{
	PROFILE_SCOPE()
	(void) json;
	return false;
}
