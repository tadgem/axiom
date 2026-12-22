#pragma once
#include "SpaceInvaders/App.hpp"

namespace SpaceInvaders
{
using namespace axm;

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

static GameObject CreateGameObject(Drawable& drawable)
{
	return GameObject(drawable, aml::Sphere{}, 100, 1.0f);
}

class Player
{
public:
	GameObject& m_Obj;
	explicit Player(GameObject& gameObject) : m_Obj(gameObject) {}

	void UpdatePlayerMovementInput(f32 deltaTime, const Input& input)
	{
		static constexpr f32 PLAYER_MOVE_SPEED_METERS    = 30.0f;
		static constexpr f32 PLAYER_MOVE_BOUNDS_METERS_X = 55.0f;

		if (input.IsKeyDown(Keycode::LEFT) || input.IsKeyDown(Keycode::A))
		{
			m_Obj.m_Drawable.m_Transform.m_Position += aml::Vec3(-PLAYER_MOVE_SPEED_METERS * deltaTime, 0.0f, 0.0f);
		}
		else if (input.IsKeyDown(Keycode::RIGHT) || input.IsKeyDown(Keycode::D))
		{
			m_Obj.m_Drawable.m_Transform.m_Position += aml::Vec3(PLAYER_MOVE_SPEED_METERS * deltaTime, 0.0f, 0.0f);
		}

		m_Obj.m_Drawable.m_Transform.m_Position =
		        JPH::Vec3::sClamp(m_Obj.m_Drawable.m_Transform.m_Position,
				                  JPH::Vec3(-PLAYER_MOVE_BOUNDS_METERS_X, -100.0f, -100.0f),
				                  JPH::Vec3(PLAYER_MOVE_BOUNDS_METERS_X, 100.0f, 100.0f));
	}
};

class Enemy : public GameObject
{};

}  // namespace SpaceInvaders
