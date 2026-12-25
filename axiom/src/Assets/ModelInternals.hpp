#pragma once

#include "Assets/Model.hpp"
#include "assimp/material.h"
#include "assimp/mesh.h"

namespace axm::detail
{
aiTextureType GetAssimpTextureType(const TextureMapType& textureType);
void          ProcessSkeletalMesh(vku::VkState& vk, aiMesh* mesh, ModelAsset* model);
void          ProcessStaticMesh(vku::VkState& vk, aiMesh* mesh, ModelAsset* model);
void          ResetMeshConversionBuffers();
}  // namespace axm::detail
