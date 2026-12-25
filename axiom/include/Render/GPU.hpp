#pragma once
#include "Core/STL.hpp"
#include "vku/Device.h"
#include "vku/Renderers.h"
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

	void      Free(vku::VkState& vk);
};

class GPU
{
public:
	vku::Unique<vku::VkState> m_VKStorage;
	vku::VkState&             m_VK;
	Samplers                  m_Samplers;
	vku::Im3dRenderer         m_Im3d;
	vku::NanoVGRenderer       m_NanoVG;
	vku::ImGuiRenderer        m_ImGui;

	explicit GPU(vku::Unique<vku::VkState>&& vk);
	GPU(const GPU&)            = delete;
	GPU& operator=(const GPU&) = delete;
	GPU(GPU&&)                 = delete;
	GPU& operator=(GPU&&)      = delete;
	~GPU();

	NO_DISCARD vku::VkState& VK();
	NO_DISCARD const vku::VkState& VK() const;
	NO_DISCARD vku::Im3dRenderer& Im3d();
	NO_DISCARD vku::NanoVGRenderer& NanoVG();
	NO_DISCARD vku::ImGuiRenderer& ImGui();
	NO_DISCARD Samplers&           GetSamplers();
};
}  // namespace axm
