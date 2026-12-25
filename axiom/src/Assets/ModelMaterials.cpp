#include "Assets/Model.hpp"
#include "Core/Profile.hpp"
#include "ModelInternals.hpp"
#include "assimp/material.h"
#include "assimp/scene.h"

aiTextureType axm::detail::GetAssimpTextureType(const axm::TextureMapType& t)
{
	PROFILE_SCOPE()
	switch (t)
	{
		case axm::TextureMapType::Albedo:
			return aiTextureType_DIFFUSE;
		case axm::TextureMapType::Normal:
			return aiTextureType_NORMALS;
		case axm::TextureMapType::AO:
			return aiTextureType_AMBIENT_OCCLUSION;
		case axm::TextureMapType::Specular:
			return aiTextureType_SPECULAR;
		case axm::TextureMapType::Metallic:
			return aiTextureType_METALNESS;
		case axm::TextureMapType::Height:
			return aiTextureType_HEIGHT;
		case axm::TextureMapType::Displacement:
			return aiTextureType_DISPLACEMENT;
		case axm::TextureMapType::Opacity:
			return aiTextureType_OPACITY;
		case axm::TextureMapType::Roughness:
			return aiTextureType_DIFFUSE_ROUGHNESS;
		case axm::TextureMapType::Emissive:
			return aiTextureType_EMISSIVE;
		default:
			return aiTextureType_UNKNOWN;
	}
}

static axm::Pair<axm::Model::MaterialEntry::Map, axm::String> GetMaterialTexture(const axm::String&   directory,
                                                                                 const aiMaterial*    material,
                                                                                 const aiTextureType& assimpTextureType,
                                                                                 const axm::TextureMapType& textureType)
{
	PROFILE_SCOPE()
	using namespace axm;
	const auto textureCount = aiGetMaterialTextureCount(material, assimpTextureType);
	if (textureCount > 0)
	{
		aiString resultPath;
		aiGetMaterialTexture(material, assimpTextureType, 0, &resultPath);
		const String      finalPath = directory + String(resultPath.C_Str());

		const AssetHandle h(finalPath, AssetType::Texture);

		return {{.m_MapType = textureType, .m_Handle = h}, finalPath};
	}

	return {{.m_MapType = TextureMapType::Unknown, .m_Handle = AssetHandle::BAD}, ""};
}

axm::DynArray<axm::AssetLoadInfo> axm::ModelAssetFactory::ProcessSceneMaterials(const String&  directory,
                                                                                const aiScene* scene,
                                                                                ModelAsset*    model)
{
	// get all materials here
	PROFILE_SCOPE();
	DynArray<AssetLoadInfo> texturesToLoad = {};

	for (size_t i = 0; i < scene->mNumMaterials; i++)
	{
		const auto*          material = scene->mMaterials[i];

		Model::MaterialEntry entry    = {};

		for (size_t j = 0; j < static_cast<size_t>(TextureMapType::Count); j++)
		{
			auto mapType = CAST(j, TextureMapType);
			const auto& [map, path] =
			        GetMaterialTexture(directory, material, detail::GetAssimpTextureType(mapType), mapType);

			if (map.m_Handle != AssetHandle::BAD)
			{
				entry.m_TextureMaps.push_back(std::move(map));
				const auto loadInfo = AssetLoadInfo{.m_Path = path, .m_AssetType = AssetType::Texture};
				if (std::ranges::find(texturesToLoad.begin(), texturesToLoad.end(), loadInfo) == texturesToLoad.end())
				{
					texturesToLoad.push_back(loadInfo);
				}
			}
		}
		model->m_Data.m_Materials.push_back(std::move(entry));
	}

	return texturesToLoad;
}
