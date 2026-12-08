#pragma once

#include <3d/WorldTransform.h>
#include <array>
#include <cstdint>
#include <math/Vector3.h>
#include <memory>

namespace KamataEngine {
class Camera;
class Model;
} // namespace KamataEngine

struct OBB;
class InputAction;
class Bullet;

/// <summary>
/// プレイヤー
/// </summary>
class Player {
public:
	// モデル群
	struct ModelGroup {
		KamataEngine::Model* player = nullptr;
		KamataEngine::Model* bullet = nullptr;
	};

	//=========================================================
	// public methods
	//=========================================================

	Player();
	~Player();

	void Initialize(const InputAction* input, const ModelGroup& models);
	void Update();
	void Draw(const KamataEngine::Camera* camera);

	void ControlImGui();

	// 当たり判定用
	OBB GetOBB() const;
	void OnCollision();
	void OnWall(const OBB& wall_obb);

	//=========================================================
	// accessor
	//=========================================================

	const KamataEngine::WorldTransform& GetWorldTransform() const { return m_world_transform; }

	int GetLife() const { return m_life; }
	bool IsAlive() const { return m_life > 0; }

	size_t GetMaxBullet() const { return k_max_bullet; }
	Bullet* GetBullet(size_t index);

	//---------------------------------------------------------

private:
	//=========================================================
	// private methods
	//=========================================================

	void Move();

	void BulletShot();

	//=========================================================
	// private variables
	//=========================================================

	// 入力
	const InputAction* m_input = nullptr;

	// モデル群
	ModelGroup m_models{};
	// ワールド変換データ
	KamataEngine::WorldTransform m_world_transform{};

	/*--- 当たり判定 ---*/

	float m_width = 1.9f;
	float m_height = 2.0f;
	float m_depth = 1.9f;

	/*--- ダメージ ---*/

	int m_life = 5;

	int m_invencible_time = 60;
	int m_invencible_timer = 0;

	/*--- 移動 ---*/

	KamataEngine::Vector3 m_velocity{};
	float m_move_speed = 10.0f;

	/*--- ---*/

	float m_turn_speed = 4.0f;

	/*--- 弾 ---*/

	static inline const uint32_t k_max_bullet = 32;
	std::array<std::unique_ptr<Bullet>, k_max_bullet> m_bullets;
	float m_bullet_speed = 24.0f;
	float m_bullet_shot_interval = 0.5f;
	float m_bullet_cool_timer = 0.0f;
};
