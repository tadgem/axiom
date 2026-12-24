#pragma once
#include "ECS/ECS.hpp"
namespace axm {
    class ECSDispatcher
    {
    private:
        DynArray<Unique<ISystem>>	p_Systems;

    public:
        template <typename SystemType, typename... Args>
        ISystem& AddSystem(Args&&... args)
        {
            static_assert(std::is_base_of_v<ISystem, SystemType> && "Type is not a derivative of ISystem");
            SystemType* sys = AXM_NEW(SystemType, std::forward<Args>(args)...);
            p_Systems.push_back(Unique<ISystem>(sys));

            return *p_Systems.back().get();
        }

        void InitSystems() const;
        void InitScene(Scene& scene) const;
        void Update(Scene& scene) const;
        void Render(Scene& scene) const;
        void CleanupScene(Scene& scene) const;
        void Cleanup() const;

        json Serialize(const Scene& scene);
        bool Deserialize(const json& json);
    };
}