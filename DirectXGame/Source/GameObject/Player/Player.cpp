#include "Player.h"

#include "Core/Time.h"
#include "GameObject/Bullet/Bullet.h"
#include "Geometry/OBB.h"
#include "Input/InputAction.h"
#include "Math/MathUtility.h"

#include <3d/Model.h>
#include <cassert>
#include <imgui.h>
#include <numbers>

using namespace KamataEngine;
using namespace MathUtility;

Player::Player() = default;

Player::~Player() = default;

void Player::Initialize(const InputAction* input, const ModelGroup& models) {
	// 入力処理のポインタを受け取る
	m_input = input;

	// モデルを受け取る(プレイヤー本体のみassertチェック)
	assert(models.player);
	m_models = models;

	// ワールド変換データを初期化
	m_world_transform.Initialize();
	m_world_transform.translation_.y = m_height * 0.5f;

	/*--- 所有オブジェクト ---*/

	// 弾
	Bullet::SetModel(m_models.bullet);
	for (auto& bullet : m_bullets) {
		bullet = std::make_unique<Bullet>();
		bullet->Initialize();
	}
}

void Player::Update() {
	if (!IsAlive()) {
		return;
	}

	Move();

	BulletShot();

	m_world_transform.translation_ += m_velocity * Time::GetInstance()->GetDeltaTime();
	UpdateWorldTransform(m_world_transform);

	if (m_invencible_timer > 0) {
		--m_invencible_timer;
	}
}

void Player::Draw(const Camera* camera) {
	if (!IsAlive()) {
		return;
	}

	if (m_invencible_timer % 5 == 0) {
		m_models.player->Draw(m_world_transform, *camera);
	}

	for (const auto& bullet : m_bullets) {
		if (bullet->IsAlive()) {
			bullet->Draw(camera);
		}
	}
}

void Player::ControlImGui() {
#ifdef USE_IMGUI
	if (!ImGui::CollapsingHeader("Player")) {
		return;
	}

	if (ImGui::TreeNode("common")) {
		ImGui::Text("translation(%.1f, %.1f, %.1f)", m_world_transform.translation_.x, m_world_transform.translation_.y, m_world_transform.translation_.z);
		ImGui::DragFloat("move_speed", &m_move_speed, 0.01f);
	}

	Bullet::ControlImGui();
#endif
}

OBB Player::GetOBB() const {
	Vector3 axis_x = {m_world_transform.matWorld_.m[0][0], m_world_transform.matWorld_.m[0][1], m_world_transform.matWorld_.m[0][2]};
	Vector3 axis_y = {m_world_transform.matWorld_.m[1][0], m_world_transform.matWorld_.m[1][1], m_world_transform.matWorld_.m[1][2]};
	Vector3 axis_z = {m_world_transform.matWorld_.m[2][0], m_world_transform.matWorld_.m[2][1], m_world_transform.matWorld_.m[2][2]};

	return OBB{
	    .center = m_world_transform.translation_,
	    .orientations = {Normalize(axis_x), Normalize(axis_y), Normalize(axis_z)},
	    .size = {(m_width * 0.5f),  (m_height * 0.5f), (m_depth * 0.5f) },
	};
}

void Player::OnCollision() {
	// 無敵時間があるなら処理をスキップ
	if (m_invencible_timer > 0) {
		return;
	}

	// 無敵時間がない場合
	if (m_invencible_timer <= 0) {
		// ライフを1減らす
		--m_life;
		// 無敵時間を設定する
		m_invencible_timer = m_invencible_time;
	}
}

void Player::OnWall(const OBB& wall_obb) {
	const float half_extent_x = std::abs(wall_obb.orientations[0].x) * wall_obb.size.x + std::abs(wall_obb.orientations[2].x) * wall_obb.size.x;
	const float half_extent_z = std::abs(wall_obb.orientations[0].z) * wall_obb.size.z + std::abs(wall_obb.orientations[2].z) * wall_obb.size.z;

	const float half_width = m_width * 0.5f;
	const float half_depth = m_depth * 0.5f;

	const float min_x = wall_obb.center.x - half_extent_x + half_width;
	const float max_x = wall_obb.center.x + half_extent_x - half_width;
	const float min_z = wall_obb.center.z - half_extent_z + half_depth;
	const float max_z = wall_obb.center.z + half_extent_z - half_depth;

	if (min_x <= max_x) {
		if (m_world_transform.translation_.x < min_x) {
			m_world_transform.translation_.x = min_x;
			if (m_velocity.x < 0.0f) {
				m_velocity.x = 0.0f;
			}
		} else if (m_world_transform.translation_.x > max_x) {
			m_world_transform.translation_.x = max_x;
			if (m_velocity.x > 0.0f) {
				m_velocity.x = 0.0f;
			}
		}
	}

	if (min_z <= max_z) {
		if (m_world_transform.translation_.z < min_z) {
			m_world_transform.translation_.z = min_z;
			if (m_velocity.z < 0.0f) {
				m_velocity.z = 0.0f;
			}
		} else if (m_world_transform.translation_.z > max_z) {
			m_world_transform.translation_.z = max_z;
			if (m_velocity.z > 0.0f) {
				m_velocity.z = 0.0f;
			}
		}
	}

	UpdateWorldTransform(m_world_transform);
}

Bullet* Player::GetBullet(size_t index) {
	if (index < k_max_bullet) {
		return m_bullets[index].get();
	}

	return nullptr;
}

void Player::Move() {
	Vector2 axis = m_input->GetMoveAxis();
	m_velocity.x = axis.x * m_move_speed;
	m_velocity.z = axis.y * m_move_speed;

	if (axis != Vector2{0.0f, 0.0f}) {
		// 移動方向のベクトルが向いている角度をatan2から求める
		float target_yaw = std::atan2(axis.x, axis.y);
		// 最短角度の差を求める
		float diff = std::remainder(target_yaw - m_world_transform.rotation_.y + std::numbers::pi_v<float>, 2.0f * std::numbers::pi_v<float>);
		// フレームレート非依存の補間
		m_world_transform.rotation_.y += diff * (1.0f - std::exp(-m_turn_speed * Time::GetInstance()->GetDeltaTime()));
	}
}

void Player::BulletShot() {
	if (m_bullet_cool_timer > 0.0f) {
		m_bullet_cool_timer -= Time::GetInstance()->GetDeltaTime();
	}

	if (m_input->IsPress(Action::ATTACK)) {
		if (m_bullet_cool_timer <= 0.0f) {
			for (const auto& bullet : m_bullets) {
				if (!bullet->IsAlive()) {
					m_bullet_cool_timer = m_bullet_shot_interval;

					// 正面を求める
					Vector3 forward = {m_world_transform.matWorld_.m[2][0], m_world_transform.matWorld_.m[2][1], m_world_transform.matWorld_.m[2][2]};
					forward = Normalize(forward);

					Vector3 bullet_velocity = -forward * m_bullet_speed;
					bullet->Fire(m_world_transform.translation_, bullet_velocity);

					break;
				}
			}
		}
	}

	for (const auto& bullet : m_bullets) {
		if (bullet->IsAlive()) {
			bullet->Update();
		}
	}
}
