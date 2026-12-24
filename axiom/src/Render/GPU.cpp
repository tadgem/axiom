#include "Render/GPU.hpp"

#include "vku/Init.h"

axm::GPU::GPU(vku::Unique<vku::VkState>&& vk) : m_VKStorage(std::move(vk)), m_VK(*m_VKStorage)
{
	VKU_ASSERT(m_VKStorage != nullptr, "GPU requires a valid owned VkState");
	m_VkIm3d                 = vku::LoadIm3D(m_VK);
	m_SwapchainIm3dViewState = vku::AddIm3dForForwardPass(m_VK, m_VkIm3d, false);
}

axm::GPU::~GPU()
{
	// Release GPU-owned wrapper resources before tearing down the device.
	m_SwapchainIm3dViewState = {};
	m_VkIm3d                 = {};
	m_Samplers.Free(m_VK);
	vku::init::Quit(m_VK);
}
