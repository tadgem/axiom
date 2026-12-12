#include "ECS/TransformECS.hpp"

#include "Core/Profile.hpp"
void axm::TransformSystem::InitSystem()
{
	PROFILE_SCOPE()
}
void axm::TransformSystem::InitScene(Scene& scene)
{
	PROFILE_SCOPE()
}
void axm::TransformSystem::Update(Scene& scene)
{
	PROFILE_SCOPE()
}
void axm::TransformSystem::Render(Scene& scene)
{
	PROFILE_SCOPE()
}
void axm::TransformSystem::CleanupScene(Scene& scene)
{
	PROFILE_SCOPE()
}
void axm::TransformSystem::Cleanup(){PROFILE_SCOPE()} axm::json axm::TransformSystem::Serialize(const Scene& scene)
{
	PROFILE_SCOPE()
	return json();
}
bool axm::TransformSystem::Deserialize(const json& json)
{
	PROFILE_SCOPE()
	return true;
}
