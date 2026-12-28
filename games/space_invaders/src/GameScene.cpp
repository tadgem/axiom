#include "Core/Debug.hpp"
#include "Game.hpp"

using namespace axm;

bool SpaceInvaders::Game::InitializeScene()
{
	AssetManager& assets             = m_Engine.GetAssetManager();

	AssetHandle enemyUfoBronzeHandle = assets.LoadAsset("/models/space_invaders/EnemyUFOBronze.glb", AssetType::Model);
	AssetHandle enemyUfoSilverHandle = assets.LoadAsset("/models/space_invaders/EnemyUFOSilver.glb", AssetType::Model);
	AssetHandle enemyUfoGoldHandle   = assets.LoadAsset("/models/space_invaders/EnemyUFOGold.glb", AssetType::Model);
	AssetHandle playerHandle         = assets.LoadAsset("/models/space_invaders/PlayerShip.glb", AssetType::Model);

	assets.WaitAllAssets();
	AXM_LOG_INFO("All assets loaded")
	AXM_LOG_INFO("Initializing scene")

	ModelAsset* enemyUfoBronzeAsset = assets.GetAsset<ModelAsset>(enemyUfoBronzeHandle);
	ModelAsset* enemyUfoSilverAsset = assets.GetAsset<ModelAsset>(enemyUfoSilverHandle);
	ModelAsset* enemyUfoGoldAsset   = assets.GetAsset<ModelAsset>(enemyUfoGoldHandle);
	ModelAsset* playerAsset         = assets.GetAsset<ModelAsset>(playerHandle);
	if (!enemyUfoBronzeAsset || !enemyUfoSilverAsset || !enemyUfoGoldAsset || !playerAsset)
	{
		AXM_LOG_ERROR("SpaceInvaders: failed to load required model assets");
		return false;
	}

	m_PlayerObject                                    = MakeUnique<GameObject>(CreateModelObject(playerAsset));
	m_PlayerObject->m_Drawable.m_Transform.m_Position = aml::Vec3(0.0f, 0.0f, 0.0f);
	m_PlayerObject->m_Drawable.m_Transform.m_Euler    = aml::Vec3(90.0f, 0.0f, 0.0f);
	m_Player                                          = MakeUnique<Player>(*m_PlayerObject);

	auto create_enemy_row                             = [&](float height, ModelAsset* asset)
	{
		height += 8.0f;
		for (size_t x = 0; x < 16; ++x)
		{
			aml::Vec3  origin                       = aml::Vec3(-55.5f, height, 0.0f);
			aml::Vec3  spawnPosition                = origin + aml::Vec3(7.25f * static_cast<float>(x), 0.0f, 0.0f);
			GameObject enemy                        = CreateModelObject(asset);
			enemy.m_Drawable.m_Transform.m_Position = spawnPosition;
			enemy.m_Drawable.m_Transform.m_Euler    = aml::Vec3(20.0f, 0.0f, 0.0f);
		}
	};

	create_enemy_row(4.0f, enemyUfoBronzeAsset);
	create_enemy_row(8.0f, enemyUfoBronzeAsset);
	create_enemy_row(12.0f, enemyUfoSilverAsset);
	create_enemy_row(16.0f, enemyUfoSilverAsset);
	create_enemy_row(20.0f, enemyUfoGoldAsset);
	return true;
}
