#include "Render/GPU.hpp"
axm::GPU::GPU(vku::VkState& vk) : m_VK(std::move(vk))
{
	m_VkIm3d                 = vku::LoadIm3D(m_VK);
	m_SwapchainIm3dViewState = vku::AddIm3dForForwardPass(m_VK, m_VkIm3d, false);
}
void axm::GPU::Free()
{
	vku::FreeIm3dViewport(m_VK, m_SwapchainIm3dViewState);
	vku::FreeIm3d(m_VK, m_VkIm3d);
}
