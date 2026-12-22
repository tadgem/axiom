#include "Render/GPU.hpp"
axm::GPU::GPU(vku::VkState& vk) : m_VK(std::move(vk))
{
	m_VkIm3d                 = vku::LoadIm3D(vk);
	m_SwapchainIm3dViewState = vku::AddIm3dForForwardPass(vk, m_VkIm3d, false);
}
