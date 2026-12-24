#include "ECS/ECS.hpp"

#include "Core/Profile.hpp"

axm::Entity axm::Scene::CreateEntity()
{
	PROFILE_SCOPE()
	return Entity(*this);
}

void axm::Scene::DestroyEntity(const Entity& entity)
{
	PROFILE_SCOPE()
	m_World.delete_with(entity.m_Entity);
}

flecs::entity axm::Scene::GenerateEntityHandle() const
{
	PROFILE_SCOPE()
	return m_World.entity();
}
