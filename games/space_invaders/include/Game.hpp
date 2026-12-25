#pragma once
#include "Axiom.hpp"

namespace SpaceInvaders
{
using namespace axm;

struct Drawable
{
	AssetHandle     m_TextureAsset;
	Texture*        m_Texture = nullptr;
	const GPUMesh*  m_Mesh    = nullptr;
	vku::Material   m_Material;
	Transform       m_Transform;

	static Drawable Default;
};

class GameObject
{
public:
	GameObject(Drawable& m_drawable, const aml::Sphere& m_sphere, u32 m_health, f32 m_move_speed)
	    : m_Drawable(m_drawable), m_Sphere(m_sphere), m_Health(m_health), m_MoveSpeed(m_move_speed)
	{}

	Drawable&   m_Drawable;
	aml::Sphere m_Sphere;
	u32         m_Health    = 100;
	f32         m_MoveSpeed = 1.0f;
};

class Player
{
public:
	GameObject& m_Obj;
	explicit Player(GameObject& gameObject) : m_Obj(gameObject) {}

	void UpdatePlayerMovementInput(f32 deltaTime, const Input& input);
};

class Enemy : public GameObject
{};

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
	Unique<GameObject>  m_PlayerObject;
	Unique<Player>      m_Player;

	DebugState          m_DebugState = EnableImGuiOverlay;

	bool                InitializeScene();
	void                Run();
	GameObject          CreateModelObject(ModelAsset* model);
};

Game     CreateGame();
Drawable CreateDrawable(vku::VkState& vk, vku::ShaderProgram& shader, const ModelAsset* model);

}  // namespace SpaceInvaders
