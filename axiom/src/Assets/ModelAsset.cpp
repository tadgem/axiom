#include "Assets/Model.hpp"
#include "Assets/VfsppIO.hpp"
#include "Core/Profile.hpp"
#include "ModelInternals.hpp"
#include "assimp/cimport.h"
#include "assimp/postprocess.h"
#include "assimp/scene.h"

axm::ModelAssetFactory::ModelAssetFactory(vfspp::VirtualFileSystem& vfs, vku::VkState& vk)
    : AssetFactory(vfs, AssetType::Model), m_VK(vk)
{}

axm::AssetLoadResult axm::ModelAssetFactory::LoadAsset(const Filesystem::path& path) const
{
	PROFILE_SCOPE()

	static constexpr auto IMPORT_FLAGS =
	        aiProcess_Triangulate | aiProcess_CalcTangentSpace | aiProcess_OptimizeMeshes | aiProcess_GenSmoothNormals |
	        aiProcess_OptimizeGraph | aiProcess_LimitBoneWeights | aiProcess_FixInfacingNormals |
	        aiProcess_FindInvalidData | aiProcess_GenBoundingBoxes | aiProcess_FlipWindingOrder;

	AssetLoadResult result     = {};

	auto*           modelAsset = AXM_NEW(ModelAsset, String(path.string()), {});
	auto*           transient  = AXM_NEW(ModelAssetTransient, modelAsset);

	transient->m_TransientData.m_Importer.SetIOHandler(new VfsppIOSystem(m_FileSystem));
	transient->m_TransientData.m_Scene =
	        transient->m_TransientData.m_Importer.ReadFile(path.generic_string(), IMPORT_FLAGS);

	if (!transient->m_TransientData.m_Scene)
	{
		result.m_Next =
		        AssetErrorMessage{.m_Message = "ModelAssetFactory : failed to open file at " + String(path.string())};
		AXM_DELETE(ModelAssetTransient, transient);
		AXM_DELETE(ModelAsset, modelAsset);
		return result;
	}

	const auto dir         = String(path.parent_path().generic_string()) + "/";
	auto       nextAssets  = ProcessSceneMaterials(dir, transient->m_TransientData.m_Scene, modelAsset);

	transient->m_NumSteps  = static_cast<u16>(transient->m_TransientData.m_Scene->mNumMeshes);
	result.m_Next          = dynamic_cast<AssetTransient*>(transient);
	result.m_NewAssetTasks = std::move(nextAssets);
	return result;
}

void axm::ModelAssetFactory::UnloadAsset(Asset* asset) const
{
	PROFILE_SCOPE()
	auto* model = dynamic_cast<ModelAsset*>(asset);
	if (model == nullptr)
	{
		return;
	}

	AXM_LOG_INFO("ModelAssetFactory::UnloadAsset freeing {} meshes", model->m_Data.m_Meshes.size());
	model->m_Data.m_Meshes.clear();
	model->m_Data.m_SkeletalMeshes.clear();
}

void axm::ModelAssetFactory::ProcessAssetTransient(AssetTransient* data) const
{
	PROFILE_SCOPE()
	auto*       transient = dynamic_cast<ModelAssetTransient*>(data);
	ModelAsset* model     = transient->GetConcreteAsset();
	auto*       mesh      = transient->m_TransientData.m_Scene->mMeshes[transient->m_CurrentStep++];

	AXM_LOG_INFO("Processing scene {}", transient->m_TransientData.m_Scene->mName.C_Str());

	if (!mesh->HasNormals())
	{
		AXM_LOG_ERROR("Mesh {} does not have any normals", model->m_Path.generic_string());
	}
	if (mesh->HasBones())
	{
		detail::ProcessSkeletalMesh(m_VK, mesh, model);
	}
	else
	{
		detail::ProcessStaticMesh(m_VK, mesh, model);
	}
}

void axm::ModelAssetFactory::OnTransientComplete(AssetTransient* data) const
{
	PROFILE_SCOPE()
	auto* transient = dynamic_cast<ModelAssetTransient*>(data);
	transient->m_TransientData.m_Importer.FreeScene();

	detail::ResetMeshConversionBuffers();
}
