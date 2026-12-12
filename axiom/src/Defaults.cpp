#include "Assets/Defaults.hpp"

#include "Assets/Model.hpp"
#include "Assets/TextureAsset.hpp"
#include "Core/Engine.hpp"
#include "Core/Profile.hpp"
#include "ECS/Defaults.hpp"
#include "ECS/MeshECS.hpp"
#include "ECS/TransformECS.hpp"
void axm::AddDefaultAssetHandlers(AxiomEngine& e)
{
	PROFILE_SCOPE()
	e.m_AssetManager.AddAssetFactory<AssetType::Texture, TextureAssetFactory>(*e.m_Renderer.m_GPU);
	e.m_AssetManager.AddAssetFactory<AssetType::Model, ModelAssetFactory>(e.m_Renderer.m_GPU->m_VK);
}
void axm::AddDefaultECSSystems(AxiomEngine& e)
{
	e.m_ECS.AddSystem<MeshSystem>();
	e.m_ECS.AddSystem<TransformSystem>();
}
