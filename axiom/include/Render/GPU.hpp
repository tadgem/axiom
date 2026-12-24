#pragma once
#include "Core/STL.hpp"
#include "vku/vku.h"
namespace axm
{
// Engine-owned shared image samplers. The vku::VkState itself is the
// single source of truth for device, queues and swapchain.
struct Samplers
{
	VkSampler m_LinearClampSampler  = VK_NULL_HANDLE;
	VkSampler m_LinearWrapSampler   = VK_NULL_HANDLE;
	VkSampler m_NearestClampSampler = VK_NULL_HANDLE;
	VkSampler m_NearestWrapSampler  = VK_NULL_HANDLE;

	void      Free(vku::VkState& vk)
	{
		auto destroy = [&](VkSampler& sampler)
		{
			if (sampler != VK_NULL_HANDLE)
			{
				VKU_ASSERT(vk.m_LogicalDevice != VK_NULL_HANDLE,
				           "Cannot destroy sampler without a valid Vulkan device");
				vkDestroySampler(vk.m_LogicalDevice, sampler, nullptr);
				sampler = VK_NULL_HANDLE;
			}
		};
		destroy(m_LinearClampSampler);
		destroy(m_LinearWrapSampler);
		destroy(m_NearestClampSampler);
		destroy(m_NearestWrapSampler);
	}
};

class GPU
{
public:
	vku::Unique<vku::VkState> m_VKStorage;
	vku::VkState&             m_VK;
	Samplers                  m_Samplers;
	vku::VkuIm3dState         m_VkIm3d;
	vku::VkuIm3dViewState     m_SwapchainIm3dViewState;

	explicit GPU(vku::Unique<vku::VkState>&& vk);
	GPU(const GPU&)            = delete;
	GPU& operator=(const GPU&) = delete;
	GPU(GPU&&)                 = delete;
	GPU& operator=(GPU&&)      = delete;
	~GPU();
};
}  // namespace axm
