#include "ECS/Dispatcher.hpp"


void axm::ECSDispatcher::InitSystems() const {
    for (auto& system : p_Systems) {
        system->InitSystem();
    }
}

void axm::ECSDispatcher::InitScene(Scene &scene) const {
    for (auto& system : p_Systems) {
        system->InitScene(scene);
    }
}

void axm::ECSDispatcher::Update(Scene &scene) const {
    for (auto& system : p_Systems) {
        system->Update(scene);
    }
}

void axm::ECSDispatcher::Render(Scene &scene) const {
    for (auto& system : p_Systems) {
        system->Render(scene);
    }
}

void axm::ECSDispatcher::CleanupScene(Scene &scene) const {
    for (auto& system : p_Systems) {
        system->CleanupScene(scene);
    }
}

void axm::ECSDispatcher::Cleanup() const {
    for (auto& system : p_Systems) {
        system->Cleanup();
    }
}

axm::json axm::ECSDispatcher::Serialize(const Scene &scene) {
    json j = {};
    for (auto& system : p_Systems) {
        j[system->m_Hash] = system->Serialize(scene);
    }

    return j;
}

bool axm::ECSDispatcher::Deserialize(const json &json) {
    for (auto& system : p_Systems) {
        system->Deserialize(json[system->m_Hash]);
    }
}
