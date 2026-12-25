#include "Core/Profile.hpp"
#include "ModelInternals.hpp"
#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"

namespace axm::detail
{
thread_local axm::DynArray<u8>  g_VertexDataCommitBuffer;
thread_local axm::DynArray<u32> g_IndexDataCommitBuffer;

void                            PushFloatToVertexBuffer(float f)
{
	PROFILE_SCOPE()
	u8* begin = g_VertexDataCommitBuffer.data() + g_VertexDataCommitBuffer.size();

	g_VertexDataCommitBuffer.insert(g_VertexDataCommitBuffer.end(), {0, 0, 0, 0});

	memcpy(begin, &f, sizeof(float));
}

void PushBonesToVertexBuffer(axm::GPUMesh::VertexBones b)
{
	PROFILE_SCOPE()
	u8* begin = g_VertexDataCommitBuffer.data() + g_VertexDataCommitBuffer.size();

	for (size_t i = 0; i < sizeof(b); i++)
	{
		g_VertexDataCommitBuffer.push_back(0);
	}

	memcpy(begin, &b, sizeof(axm::GPUMesh::VertexBones));
}

void ProcessSkeletalMesh(vku::VkState& vk, aiMesh* mesh, axm::ModelAsset* model)
{
	PROFILE_SCOPE()
	using namespace axm;
	g_VertexDataCommitBuffer.clear();
	// TODO(LiamD) : This is horrible, we need to account for varios vertex layouts..
	g_VertexDataCommitBuffer.reserve(CAST(mesh->mNumVertices * 8 * 4, size_t));
	g_IndexDataCommitBuffer.clear();
	g_IndexDataCommitBuffer.reserve(CAST(mesh->mNumFaces * 3, size_t));

	for (size_t i = 0; i < mesh->mNumVertices; i++)
	{
		// positions
		PushFloatToVertexBuffer(mesh->mVertices[i].x);
		PushFloatToVertexBuffer(mesh->mVertices[i].y);
		PushFloatToVertexBuffer(mesh->mVertices[i].z);

		// normals
		if (mesh->HasNormals())
		{
			PushFloatToVertexBuffer(mesh->mNormals[i].x);
			PushFloatToVertexBuffer(mesh->mNormals[i].y);
			PushFloatToVertexBuffer(mesh->mNormals[i].z);
		}

		// todo: support additional tex coords
		if (mesh->HasTextureCoords(0))
		{
			PushFloatToVertexBuffer(mesh->mTextureCoords[0][i].x);
			PushFloatToVertexBuffer(mesh->mTextureCoords[0][i].y);
		}

		if (mesh->HasBones())
		{
			GPUMesh::VertexBones vertexBones = {};

			auto                 count       = 0;
			for (size_t b = 0; b < mesh->mNumBones; b++)
			{
				aiBone* bone = mesh->mBones[b];
				for (size_t w = 0; w < bone->mNumWeights; w++)
				{
					if (bone->mWeights[w].mVertexId == i)
					{
						vertexBones.m_BoneIndex[count]  = static_cast<u16>(b);
						vertexBones.m_BoneWeight[count] = f16(bone->mWeights[w].mWeight);
						count++;
					}
				}
			}

			PushBonesToVertexBuffer(vertexBones);
		}
	}

	for (size_t i = 0; i < mesh->mNumFaces; i++)
	{
		if (mesh->mFaces[i].mNumIndices != 3)
		{
			AXM_LOG_ERROR("Mesh {} has non triangular face.", model->m_Path.generic_string());
			continue;
		}
		for (unsigned int index = 0; index < mesh->mFaces[i].mNumIndices; index++)
		{
			g_IndexDataCommitBuffer.push_back(CAST(mesh->mFaces[i].mIndices[index], u32));
		}
	}

	auto gpuMesh = meshes::CreateMeshFromData(vk,
	                                          g_VertexDataCommitBuffer.data(),
	                                          g_VertexDataCommitBuffer.size() * sizeof(u8),
	                                          g_IndexDataCommitBuffer.data(),
	                                          g_IndexDataCommitBuffer.size(),
	                                          mesh->mName.C_Str());
	model->m_Data.m_SkeletalMeshes.push_back({.m_Mesh = std::move(gpuMesh), .m_MaterialIndex = mesh->mMaterialIndex});
}

void ProcessStaticMesh(vku::VkState& vk, aiMesh* mesh, axm::ModelAsset* model)
{
	PROFILE_SCOPE()
	using namespace axm;
	g_VertexDataCommitBuffer.clear();
	// TODO(LiamD) : This is horrible, we need to account for varios vertex layouts..
	g_VertexDataCommitBuffer.reserve(CAST(mesh->mNumVertices * 12 * 4, size_t));
	g_IndexDataCommitBuffer.clear();
	g_IndexDataCommitBuffer.reserve(CAST(mesh->mNumFaces * 3, size_t));

	AXM_LOG_INFO("Processing mesh {}", String(mesh->mName.C_Str()));

	for (size_t i = 0; i < mesh->mNumVertices; i++)
	{
		// positions
		PushFloatToVertexBuffer(mesh->mVertices[i].x);
		PushFloatToVertexBuffer(mesh->mVertices[i].y);
		PushFloatToVertexBuffer(mesh->mVertices[i].z);

		// normals
		if (mesh->HasNormals())
		{
			PushFloatToVertexBuffer(mesh->mNormals[i].x);
			PushFloatToVertexBuffer(mesh->mNormals[i].y);
			PushFloatToVertexBuffer(mesh->mNormals[i].z);
		}

		// todo: support additional tex coords
		if (mesh->HasTextureCoords(0))
		{
			PushFloatToVertexBuffer(mesh->mTextureCoords[0][i].x);
			PushFloatToVertexBuffer(mesh->mTextureCoords[0][i].y);
		}
	}

	for (size_t i = 0; i < mesh->mNumFaces; i++)
	{
		if (mesh->mFaces[i].mNumIndices != 3)
		{
			AXM_LOG_ERROR("Mesh {} has non triangular face.", model->m_Path.generic_string());
			continue;
		}
		for (unsigned int index = 0; index < mesh->mFaces[i].mNumIndices; index++)
		{
			g_IndexDataCommitBuffer.push_back(CAST(mesh->mFaces[i].mIndices[index], u32));
		}
	}

	auto gpuMesh = meshes::CreateMeshFromData(vk,
	                                          g_VertexDataCommitBuffer.data(),
	                                          g_VertexDataCommitBuffer.size() * sizeof(u8),
	                                          g_IndexDataCommitBuffer.data(),
	                                          g_IndexDataCommitBuffer.size(),
	                                          mesh->mName.C_Str());
	model->m_Data.m_Meshes.push_back({.m_Mesh = std::move(gpuMesh), .m_MaterialIndex = mesh->mMaterialIndex});
}

void ResetMeshConversionBuffers()
{

	PROFILE_SCOPE()
	g_VertexDataCommitBuffer.clear();
	g_VertexDataCommitBuffer.shrink_to_fit();
	g_IndexDataCommitBuffer.clear();
	g_IndexDataCommitBuffer.shrink_to_fit();
}
}  // namespace axm::detail
