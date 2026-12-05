#pragma once
#include "SpaceInvaders/GameState.hpp"
namespace SpaceInvaders
{
	using namespace axm;

	struct Drawable
	{
		AssetHandle   	m_TextureAsset;
		Texture*      	m_Texture = nullptr;
		GPUMesh       	m_Mesh;
		vku::Material 	m_Material;
		Transform		m_Transform;
	};

	class GameObject
	{
	public:
	    GameObject(Drawable* m_drawable, const aml::Sphere& m_sphere, u32 m_health, f32 m_move_speed)
	        : m_Drawable(m_drawable), m_Sphere(m_sphere), m_Health(m_health), m_MoveSpeed(m_move_speed)
	    {}

	    Drawable*			m_Drawable;
		aml::Sphere			m_Sphere;
		u32					m_Health = 100;
		f32					m_MoveSpeed = 1.0f;
	};

    static GameObject* CreateGameObject(Drawable* drawable)
	{
    	AXM_LOG("Creating GameObject. Drawable ptr: {}", CAST(drawable, void*));

		return AXM_NEW(GameObject, drawable, aml::Sphere{}, 100, 1.0f);
	}

	class Player : public GameObject
	{

	};

	class Enemy : public GameObject
	{
	};


}