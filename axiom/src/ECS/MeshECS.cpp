#include "ECS/MeshECS.hpp"

#include "Core/Profile.hpp"

void axm::MeshSystem::InitSystem()
{
	PROFILE_SCOPE()
}

void axm::MeshSystem::InitScene(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::MeshSystem::Update(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::MeshSystem::Render(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::MeshSystem::CleanupScene(Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
}

void axm::MeshSystem::Cleanup(){PROFILE_SCOPE()}

axm::json axm::MeshSystem::Serialize(const Scene& scene)
{
	PROFILE_SCOPE()
	(void) scene;
	return json();
}

bool axm::MeshSystem::Deserialize(const json& json)
{
	PROFILE_SCOPE()
	(void) json;
	return false;
}
