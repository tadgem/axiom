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
		Drawable			m_Drawable;
		aml::Sphere			m_Sphere;
		u32					m_Health = 100;
		f32					m_MoveSpeed = 1.0f;
	};

	class Player : public GameObject
	{

	};

	class Enemy : public GameObject
	{
	};


}