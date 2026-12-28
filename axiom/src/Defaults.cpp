#include "Assets/Defaults.hpp"

#include "Assets/Model.hpp"
#include "Assets/TextureAsset.hpp"
#include "Core/Engine.hpp"
#include "Core/Profile.hpp"
#include "ECS/Defaults.hpp"
#include "ECS/RendererECS.hpp"
#include "ECS/TransformECS.hpp"
void axm::AddDefaultAssetHandlers(AxiomEngine& e)
{
	PROFILE_SCOPE()
	e.GetAssetManager().AddAssetFactory<AssetType::Texture, TextureAssetFactory>(e.GetGPU());
	e.GetAssetManager().AddAssetFactory<AssetType::Model, ModelAssetFactory>(e.GetVK());
}
void axm::AddDefaultECSSystems(AxiomEngine& e)
{
	e.m_ECS.AddSystem<RendererSystem>();
	e.m_ECS.AddSystem<TransformSystem>();
}
