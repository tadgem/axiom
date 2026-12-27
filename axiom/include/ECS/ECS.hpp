#pragma once
#include "Core/JSON.hpp"
#include "flecs.h"
namespace axm
{
class Scene;

class Entity
{
public:
	flecs::entity m_Entity;

private:
	Entity(Scene& scene);

	Scene& m_ParentScene;

	template <typename ComponentType, typename... Args>
	ComponentType& AddComponent(Args&&... args)
	{
		m_Entity.set<ComponentType>(std::forward<Args>(args)...);
		return m_Entity.get<ComponentType>();
	}

	friend class Scene;
};

class Scene
{
public:
	flecs::world m_World;

	Entity       CreateEntity();
	void         DestroyEntity(const Entity& entity);

private:
	friend class Entity;

	flecs::entity GenerateEntityHandle() const;
};

class ISystem
{
public:
	const str_hash m_Hash;

	explicit ISystem(const str_hash& hash) : m_Hash(hash) {}

	virtual ~ISystem()                         = default;
	virtual void InitSystem()                  = 0;
	virtual void InitScene(Scene& scene)       = 0;
	virtual void Update(Scene& scene)          = 0;
	virtual void Render(Scene& scene)          = 0;
	virtual void CleanupScene(Scene& scene)    = 0;
	virtual void Cleanup()                     = 0;
	virtual json Serialize(const Scene& scene) = 0;
	virtual bool Deserialize(const json& json) = 0;
};

}  // namespace axm
