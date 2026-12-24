#include "Core/STL.hpp"

#include "Core/Profile.hpp"

namespace axm
{
thread_local auto g_StringHasher = std::hash<std::string_view>();

str_hash          HashString(std::string_view input)
{
	PROFILE_SCOPE()
	return g_StringHasher(input);
}

str_hash HashPath(const Filesystem::path& path)
{
	PROFILE_SCOPE()
	return g_StringHasher(path.generic_string());
}
}  // namespace axm
