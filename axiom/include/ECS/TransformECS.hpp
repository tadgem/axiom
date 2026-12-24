#pragma once
#include "ECS.hpp"
#include "Render/Transform.hpp"

namespace axm
{

struct TransformMatrix
{
	aml::Mat44 m;
};

class TransformSystem : public ISystem
{
public:
	TransformSystem() : ISystem(HashString("TransformSystem")) {}
	~TransformSystem() override = default;
	void InitSystem() override;
	void InitScene(Scene& scene) override;
	void Update(Scene& scene) override;
	void Render(Scene& scene) override;
	void CleanupScene(Scene& scene) override;
	void Cleanup() override;
	json Serialize(const Scene& scene) override;
	bool Deserialize(const json& json) override;
};
}  // namespace axm
