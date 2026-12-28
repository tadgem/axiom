#include "Render/Mesh.hpp"

#include <cstring>

#include "Core/Debug.hpp"
#include "Core/Profile.hpp"
#include "volk.h"

axm::GPUMesh axm::meshes::CreateMeshFromData(vku::VkState& vk,
                                             const void*   vertexData,
                                             u64           vertexDataSize,
                                             const u32*    indexData,
                                             u64           numIndices,
                                             const char*   label)
{
	PROFILE_SCOPE()
	(void) label;
	GPUMesh     mesh{};

	vku::Buffer vertexBuffer =
	        vku::buffers::CreateBuffer(vk,
			                           vertexDataSize,
			                           VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
			                           VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

	vku::MappedBuffer staging = vku::buffers::CreateMappedBuffer(
	        vk,
	        vertexDataSize,
	        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
	        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
	std::memcpy(staging.m_MappedAddr, vertexData, static_cast<size_t>(vertexDataSize));
	vku::buffers::CopyBuffer(vk, staging.m_GpuBuffer, vertexBuffer.m_GpuBuffer, vertexDataSize);

	vku::Buffer indexBuffer =
	        vku::buffers::CreateIndexBuffer(vk, const_cast<u32*>(indexData), static_cast<size_t>(numIndices));

	mesh.m_VertexBuffer = std::move(vertexBuffer);
	mesh.m_IndexBuffer  = std::move(indexBuffer);
	mesh.m_IndexCount   = numIndices;
	mesh.m_Valid        = true;

	return mesh;
}

void axm::meshes::Bind(const GPUMesh& mesh, VkCommandBuffer cmd)
{
	PROFILE_SCOPE()
	VKU_ASSERT(mesh.m_Valid && mesh.m_VertexBuffer.m_Owner != nullptr && mesh.m_IndexBuffer.m_Owner != nullptr,
	           "Cannot bind an invalid or moved-from mesh");
	VkDeviceSize offsets[] = {0};
	vkCmdBindVertexBuffers(cmd, 0, 1, &mesh.m_VertexBuffer.m_GpuBuffer, offsets);
	vkCmdBindIndexBuffer(cmd, mesh.m_IndexBuffer.m_GpuBuffer, 0, VK_INDEX_TYPE_UINT32);
}

void axm::meshes::DrawMesh(const Viewport& viewPort, const GPUMesh& mesh, VkCommandBuffer cmd)
{
	PROFILE_SCOPE()
	VkViewport viewport{};
	viewport.x        = 0.0f;
	viewport.y        = 0.0f;
	viewport.width    = viewPort.m_Dimensions.x;
	viewport.height   = viewPort.m_Dimensions.y;
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;

	VkRect2D scissor{
	    .offset = VkOffset2D{0, 0},
	    .extent = VkExtent2D{CAST(viewPort.m_Dimensions.x, u32), CAST(viewPort.m_Dimensions.y, u32)}
	};

	vkCmdSetViewport(cmd, 0, 1, &viewport);
	vkCmdSetScissor(cmd, 0, 1, &scissor);

	Bind(mesh, cmd);
	vkCmdDrawIndexed(cmd, CAST(mesh.m_IndexCount, u32), 1, 0, 0, 0);
}
