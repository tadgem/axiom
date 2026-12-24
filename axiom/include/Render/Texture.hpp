#pragma once

#include "Core/Prim.hpp"
#include "Core/STL.hpp"
#include "Render/GPU.hpp"

namespace axm
{

enum TextureMapType
{
	Unknown = -1,
	Albedo,
	Normal,
	Specular,
	Metallic,
	Opacity,
	Height,
	Displacement,
	Roughness,
	AO,
	Emissive,
	Count
};

struct Texture
{
	vku::Texture           m_Texture;
	bool                   m_Valid = false;

	NO_DISCARD bool        Valid() const { return m_Valid && m_Texture.m_Owner != nullptr; }
	NO_DISCARD VkImageView View() const
	{
		VKU_ASSERT(Valid(), "Cannot access view of an invalid or moved-from texture");
		return m_Texture.m_ImageView;
	}
	NO_DISCARD VkSampler Sampler() const
	{
		VKU_ASSERT(Valid(), "Cannot access sampler of an invalid or moved-from texture");
		return m_Texture.m_Sampler;
	}
	NO_DISCARD VkFormat Format() const
	{
		VKU_ASSERT(Valid(), "Cannot access format of an invalid or moved-from texture");
		return m_Texture.m_Format;
	}
	void           Free(vku::VkState& vk);
	static Texture BAD();
};

struct CPUTextureData
{
	void* m_Data  = nullptr;
	u32   m_Width = 0, m_Height = 0, m_NumChannels = 0;

	void  Release() const;
};

namespace textures
{

	NO_DISCARD CPUTextureData LoadCPUTextureDataFromMemory(std::span<const u8> data);
	NO_DISCARD CPUTextureData LoadCPUTextureDataFromFile(const Filesystem::path& path);

	NO_DISCARD Texture
	CreateTexture2D(GPU& gpu, const void* data, VkFormat format, u32 w, u32 h, const char* label = "UNKNOWN");

}  // namespace textures

}  // namespace axm
