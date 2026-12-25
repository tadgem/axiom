#include "Render/GPU.hpp"

#include "vku/Init.h"
#include "volk.h"
#include "Core/Profile.hpp"

void axm::Samplers::Free(vku::VkState& vk)
{
	PROFILE_SCOPE()
	auto destroy = [&](VkSampler& sampler)
	{
		if (sampler != VK_NULL_HANDLE)
		{
			VKU_ASSERT(vk.m_LogicalDevice != VK_NULL_HANDLE, "Cannot destroy sampler without a valid Vulkan device");
			vkDestroySampler(vk.m_LogicalDevice, sampler, nullptr);
			sampler = VK_NULL_HANDLE;
		}
	};
	destroy(m_LinearClampSampler);
	destroy(m_LinearWrapSampler);
	destroy(m_NearestClampSampler);
	destroy(m_NearestWrapSampler);
}

axm::GPU::GPU(vku::Unique<vku::VkState>&& vk)
    : m_VKStorage(std::move(vk)), m_VK(*m_VKStorage), m_Im3d(m_VK), m_NanoVG(m_VK), m_ImGui(m_VK)
{
	VKU_ASSERT(m_VKStorage != nullptr, "GPU requires a valid owned VkState");
}

axm::GPU::~GPU()
{

	// Release GPU-owned wrapper resources before tearing down the device.
	m_Im3d.Reset();
	m_Samplers.Free(m_VK);
	vku::init::Quit(m_VK);
}

vku::VkState& axm::GPU::VK()
{
	return m_VK;
}

const vku::VkState& axm::GPU::VK() const
{
	return m_VK;
}

vku::Im3dRenderer& axm::GPU::Im3d()
{
	return m_Im3d;
}

vku::NanoVGRenderer& axm::GPU::NanoVG()
{
	return m_NanoVG;
}

vku::ImGuiRenderer& axm::GPU::ImGui()
{
	return m_ImGui;
}

axm::Samplers& axm::GPU::GetSamplers()
{
	return m_Samplers;
}
