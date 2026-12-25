#pragma once
#include "Core/STL.hpp"
#include "vku/Shader.h"

namespace axm
{

// Owns a vku::ShaderProgram compiled from GLSL source. Source is compiled at
// runtime (shaderc), so shader text files can be edited and reloaded without
// rebuilding the application.
class Shader
{
public:
	Shader() = default;

	Shader(vku::VkState& vk, const String& vertPath, const String& fragPath);
	Shader(vku::VkState& vk, const String& computePath);

	Shader(const Shader&)                = delete;
	Shader& operator=(const Shader&)     = delete;
	Shader(Shader&&) noexcept            = default;
	Shader& operator=(Shader&&) noexcept = default;
	~Shader()                            = default;

	NO_DISCARD bool    Valid() const { return m_Valid && m_Program.m_Owner != nullptr; }

	// Recompiles from the recorded paths into a new program. On failure the
	// existing program is kept and false is returned.
	NO_DISCARD bool    Reload(vku::VkState& vk);

	vku::ShaderProgram m_Program;
	bool               m_Valid     = false;
	bool               m_IsCompute = false;
	String             m_VertexPath;
	String             m_FragmentPath;
	String             m_ComputePath;
};

}  // namespace axm
