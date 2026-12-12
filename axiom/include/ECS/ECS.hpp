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

	flecs::entity GenerateEntityHandle();
};

class ISystem
{
public:
	virtual ~ISystem() {}
	virtual void InitSystem()                  = 0;
	virtual void InitScene(Scene& scene)       = 0;
	virtual void Update(Scene& scene)          = 0;
	virtual void Render(Scene& scene)          = 0;
	virtual void CleanupScene(Scene& scene)    = 0;
	virtual void Cleanup()                     = 0;
	virtual json Serialize(const Scene& scene) = 0;
	virtual bool Deserialize(const json& json) = 0;
};

class ECSDispatcher
{
private:
	DynArray<Unique<ISystem>> m_Systems;

public:
	template <typename SystemType, typename... Args>
	ISystem& AddSystem(Args&&... args)
	{
		static_assert(std::is_base_of_v<ISystem, SystemType> && "Type is not a derivative of ISystem");
		SystemType* sys = AXM_NEW(SystemType, std::forward<Args>(args)...);
		m_Systems.push_back(Unique<ISystem>(sys));

		return *m_Systems.back().get();
	}
};
}  // namespace axm
