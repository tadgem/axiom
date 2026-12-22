#pragma once
#include "Axiom.hpp"

namespace SpaceInvaders
{
using namespace axm;
struct Drawable
{
	AssetHandle     m_TextureAsset;
	Texture*        m_Texture = nullptr;
	GPUMesh         m_Mesh;
	vku::Material   m_Material;
	Transform       m_Transform;

	static Drawable Default;
};

struct Game
{
	enum DebugState : u32
	{
		None               = 0,
		EnableDebugFlyCam  = 1 << 0,
		EnableImGuiOverlay = 1 << 1,
	};

	AxiomEngine         m_Engine;
	Camera              m_Cam;

	Shader              m_Shader;
	vku::VkPipelineData m_Pipeline;
	DynArray<Drawable>  m_Drawables;

	DebugState          m_DebugState = EnableImGuiOverlay;

	void                Free();
};

Game     CreateGame();
Drawable CreateDrawable(vku::VkState& vk, vku::ShaderProgram& shader, const ModelAsset* model);
}  // namespace SpaceInvaders
