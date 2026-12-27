#include "../../include/Core/Utils.hpp"

#include <fstream>
#include <iostream>

#include "Core/Profile.hpp"

axm::DynArray<u8> axm::Utils::LoadBinaryFromPath(const Filesystem::path& path)
{
	PROFILE_SCOPE()
	std::ifstream file{path.c_str(), std::ios::binary | std::ios::ate};

	if (!file.is_open())
	{
		return {};
	}

	const auto fileSize = file.tellg();
	if (fileSize < 0)
	{
		return {};
	}

	file.seekg(std::ios::beg);

	DynArray<u8> vec = {};
	vec.resize(CAST(fileSize, size_t));
	file.read(reinterpret_cast<char*>(std::data(vec)), fileSize);

	return vec;
}
JPH::Mat44 axm::Utils::CreateModelMatrix(const aml::Vec3& pos, const aml::Vec3& euler, const aml::Vec3& scale)
{
	PROFILE_SCOPE()
	const auto eulerRadians  = aml::Vec3{aml::DegreesToRadians(euler.GetX()),
	                                     aml::DegreesToRadians(euler.GetY()),
	                                     aml::DegreesToRadians(euler.GetZ())};

	const auto translation   = aml::Mat44::sTranslation(pos);

	const auto quat_rotation = aml::Quat::sEulerAngles(eulerRadians);
	const auto rotation      = aml::Mat44::sRotation(quat_rotation);
	const auto mat_scale     = aml::Mat44::sScale(scale);

	return translation * rotation * mat_scale;
}
JPH::Mat44 axm::Utils::CreateViewMatrix(const aml::Vec3& pos, const aml::Vec3& euler)
{
	PROFILE_SCOPE()
	const auto eulerRadians  = aml::Vec3{aml::DegreesToRadians(euler.GetX()),
	                                     aml::DegreesToRadians(euler.GetY()),
	                                     aml::DegreesToRadians(euler.GetZ())};

	const auto translation   = aml::Mat44::sTranslation(-pos);

	const auto quat_rotation = aml::Quat::sEulerAngles(eulerRadians).Conjugated();
	const auto rotation      = aml::Mat44::sRotation(quat_rotation);
	return rotation * translation;
}
