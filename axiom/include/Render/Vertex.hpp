#pragma once
#include <cstddef>

#include "Core/Maths.hpp"
#include "Core/Prim.hpp"
#include "Render/Mesh.hpp"
#include "vku/Device.h"
#include "vku/PipelineState.h"

namespace axm::vertex
{

// Interleaved position(3) / normal(3) / uv(2) vertex used by models.
struct PosNormalUV
{
	aml::Float3                   m_Pos;
	aml::Float3                   m_Normal;
	aml::Float2                   m_UV;

	static vku::VertexDescription GetVertexDescription(vku::VkState& vk)
	{
		vku::VertexDescription          desc(*vk.m_CPUAllocator);

		VkVertexInputBindingDescription binding{};
		binding.binding   = 0;
		binding.stride    = sizeof(PosNormalUV);
		binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		desc.m_BindingDescriptions.push_back(binding);

		VkVertexInputAttributeDescription pos{};
		pos.binding  = 0;
		pos.location = 0;
		pos.format   = VK_FORMAT_R32G32B32_SFLOAT;
		pos.offset   = static_cast<uint32_t>(offsetof(PosNormalUV, m_Pos));
		desc.m_AttributeDescriptions.push_back(pos);

		VkVertexInputAttributeDescription normal{};
		normal.binding  = 0;
		normal.location = 1;
		normal.format   = VK_FORMAT_R32G32B32_SFLOAT;
		normal.offset   = static_cast<uint32_t>(offsetof(PosNormalUV, m_Normal));
		desc.m_AttributeDescriptions.push_back(normal);

		VkVertexInputAttributeDescription uv{};
		uv.binding  = 0;
		uv.location = 2;
		uv.format   = VK_FORMAT_R32G32_SFLOAT;
		uv.offset   = static_cast<uint32_t>(offsetof(PosNormalUV, m_UV));
		desc.m_AttributeDescriptions.push_back(uv);

		return desc;
	}
};
struct PosNormalUVBone
{
	aml::Float3                   m_Pos;
	aml::Float3                   m_Normal;
	aml::Float2                   m_UV;
	GPUMesh::VertexBones          m_Bones;

	static vku::VertexDescription GetVertexDescription(vku::VkState& vk)
	{
		vku::VertexDescription          desc(*vk.m_CPUAllocator);

		VkVertexInputBindingDescription binding{};
		binding.binding   = 0;
		binding.stride    = sizeof(PosNormalUVBone);
		binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		desc.m_BindingDescriptions.push_back(binding);

		VkVertexInputAttributeDescription pos{};
		pos.binding  = 0;
		pos.location = 0;
		pos.format   = VK_FORMAT_R32G32B32_SFLOAT;
		pos.offset   = static_cast<uint32_t>(offsetof(PosNormalUVBone, m_Pos));
		desc.m_AttributeDescriptions.push_back(pos);

		VkVertexInputAttributeDescription normal{};
		normal.binding  = 0;
		normal.location = 1;
		normal.format   = VK_FORMAT_R32G32B32_SFLOAT;
		normal.offset   = static_cast<uint32_t>(offsetof(PosNormalUVBone, m_Normal));
		desc.m_AttributeDescriptions.push_back(normal);

		VkVertexInputAttributeDescription uv{};
		uv.binding  = 0;
		uv.location = 2;
		uv.format   = VK_FORMAT_R32G32_SFLOAT;
		uv.offset   = static_cast<uint32_t>(offsetof(PosNormalUVBone, m_UV));
		desc.m_AttributeDescriptions.push_back(uv);

		VkVertexInputAttributeDescription bonesIdx{};
		bonesIdx.binding  = 0;
		bonesIdx.location = 3;
		bonesIdx.format   = VK_FORMAT_R16G16B16A16_UINT;
		bonesIdx.offset   = static_cast<uint32_t>(offsetof(PosNormalUVBone, m_Bones.m_BoneIndex));
		desc.m_AttributeDescriptions.push_back(bonesIdx);

		VkVertexInputAttributeDescription bonesWeight{};
		bonesWeight.binding  = 0;
		bonesWeight.location = 4;
		bonesWeight.format   = VK_FORMAT_R16G16B16A16_UNORM;
		bonesWeight.offset   = static_cast<uint32_t>(offsetof(PosNormalUVBone, m_Bones.m_BoneWeight));
		desc.m_AttributeDescriptions.push_back(bonesWeight);

		return desc;
	}
};
}  // namespace axm::vertex
