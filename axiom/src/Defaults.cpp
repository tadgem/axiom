#include "Assets/Defaults.hpp"

#include "Assets/Model.hpp"
#include "Assets/TextureAsset.hpp"
#include "Core/Engine.hpp"
#include "Core/Profile.hpp"

void axm::AddDefaultAssetHandlers(AxiomEngine& e)
{
	PROFILE_SCOPE()
	e.m_AssetManager.AddAssetFactory<AssetType::Texture, TextureAssetFactory>(*e.m_Renderer.m_GPU);
	e.m_AssetManager.AddAssetFactory<AssetType::Model, ModelAssetFactory>(e.m_Renderer.m_GPU->m_VK);
}
