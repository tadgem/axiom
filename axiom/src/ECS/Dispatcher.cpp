#include "ECS/Dispatcher.hpp"

#include "Core/Profile.hpp"

void axm::ECSDispatcher::InitSystems() const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->InitSystem();
	}
}

void axm::ECSDispatcher::InitScene(Scene& scene) const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->InitScene(scene);
	}
}

void axm::ECSDispatcher::Update(Scene& scene) const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->Update(scene);
	}
}

void axm::ECSDispatcher::Render(Scene& scene) const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->Render(scene);
	}
}

void axm::ECSDispatcher::CleanupScene(Scene& scene) const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->CleanupScene(scene);
	}
}

void axm::ECSDispatcher::Cleanup() const
{
	PROFILE_SCOPE()
	for (auto& system : p_Systems)
	{
		system->Cleanup();
	}
}

axm::json axm::ECSDispatcher::Serialize(const Scene& scene)
{
	PROFILE_SCOPE()
	json j = {};
	for (auto& system : p_Systems)
	{
		j[system->m_Hash] = system->Serialize(scene);
	}

	return j;
}

bool axm::ECSDispatcher::Deserialize(const json& json)
{
	PROFILE_SCOPE()
	bool result = true;
	for (auto& system : p_Systems)
	{
		result = system->Deserialize(json[system->m_Hash]) && result;
	}
	return result;
}
