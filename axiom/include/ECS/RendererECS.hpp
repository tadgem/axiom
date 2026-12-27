#pragma once
#include "Assets/Assets.hpp"
#include "ECS.hpp"
#include "Render/Mesh.hpp"
#include "vku/Material.h"

namespace axm
{

struct MeshComponent
{
	GPUMesh     m_Mesh;
	AssetHandle m_Handle;
};

struct MaterialComponent
{
	vku::Material m_Material;
};

class RendererSystem : public ISystem
{
public:
	RendererSystem() : ISystem(HashString("RendererSystem")) {}
	~RendererSystem() override = default;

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
