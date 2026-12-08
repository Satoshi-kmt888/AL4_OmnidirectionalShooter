#define NOMINMAX
#include "GameScene.h"

#include "Core/Time.h"
#include "GameObject/Bullet/Bullet.h"
#include "GameObject/Camera/CameraController.h"
#include "GameObject/Camera/DebugCamera.h"
#include "GameObject/Enemy/Enemy.h"
#include "GameObject/Player/Player.h"
#include "GameObject/World/Ground.h"
#include "GameObject/World/SkySphere.h"
#include "GameObject/World/Wall.h"
#include "Geometry/OBB.h"
#include "Geometry/Sphere.h"
#include "Input/InputAction.h"
#include "Math/MathUtility.h"
#include "Physics/Collision.h"
#include "Wipe/WipeManager.h"

#include <3d/AxisIndicator.h>
#include <3d/Model.h>
#include <algorithm>
#include <base/TextureManager.h>
#include <imgui.h>

using namespace KamataEngine;
using namespace MathUtility;

namespace {
constexpr float k_digit_cell_size = 64.0f;

float CalcDigit(uint32_t digit) {
	if (digit == 0) {
		return 9.0f * k_digit_cell_size;
	}

	return static_cast<float>(digit - 1) * k_digit_cell_size;
}
} // namespace

GameScene::GameScene() = default;

GameScene::~GameScene() = default;

void GameScene::Enter() {
	// 入力処理を初期化
	m_input = std::make_unique<InputAction>();
	m_input->Register();

	// カメラを初期化
	m_camera.Initialize();
	// デバッグカメラを初期化
	m_debug_camera = std::make_unique<DebugCamera>();
	m_debug_camera->Initialize();

#ifdef DEVELOP
	// デバッグ用軸インジケーターを初期化(Developビルドでは常に表示する)
	m_axis = AxisIndicator::GetInstance();
	m_axis->Initialize();
	AxisIndicator::SetTargetCamera(&m_camera);
	AxisIndicator::SetVisible(true);
#endif

	//=========================================================
	// game object
	//=========================================================

	/*--- ワールド ---*/

	// 天球
	m_skysphere = std::make_unique<Skysphere>();
	m_skysphere->Initialize(Model::CreateFromOBJ("skysphere"));

	// 地面
	m_ground = std::make_unique<Ground>();
	m_ground->Initialize(Model::CreateFromOBJ("ground"));

	// 壁
	m_wall = std::make_unique<Wall>();
	m_wall->Initialize(Model::CreateFromOBJ("wall"));

	/*--- プレイヤー ---*/

	// モデル群を作成
	Player::ModelGroup player_models{
	    .player = Model::CreateFromOBJ("player"),
	    .bullet = Model::CreateSphere(),
	};

	m_player = std::make_unique<Player>();
	m_player->Initialize(m_input.get(), player_models);

	/*--- 敵 ---*/

	Enemy::SetModel(Model::CreateFromOBJ("axis"));
	m_enemies.clear();

	m_wave_data.id = 1;
	m_wave_data = CreateWave();
	m_spawned_count = 0;
	m_kill_count = 0;

	UpdateGameObjects();

	/*--- カメラコントローラー ---*/

	m_camera_controller = std::make_unique<CameraController>();
	m_camera_controller->Initialize(&m_camera);
	m_camera_controller->SetTarget(&m_player->GetWorldTransform());
	m_camera_controller->Update();

	//=========================================================
	// UI
	//=========================================================

	// プレイヤーライフ
	m_sprites_player_life.resize(static_cast<size_t>(m_player->GetLife()));
	for (int i = 0; i < m_player->GetLife(); ++i) {
		m_sprites_player_life[i].reset(Sprite::Create(TextureManager::Load("Image/GameScene/herat.png"), Vector2{0.0f, 0.0f}));
		Vector2 position = {m_sprite_player_life_pos.x + static_cast<float>(i) * m_sprite_player_life_pos_interval, m_sprite_player_life_pos.y};
		m_sprites_player_life[i]->SetPosition(position);
		m_sprites_player_life[i]->SetSize(m_sprite_player_life_size);
		m_sprites_player_life[i]->SetAnchorPoint({0.5f, 0.5f});
	}

	// のこり
	m_sprite_rest.reset(Sprite::Create(TextureManager::Load("Image/GameScene/rest.png"), Vector2{0.0f, 0.0f}));
	m_sprite_rest->SetPosition(m_sprite_rest_pos);
	m_sprite_rest->SetSize(m_sprite_rest_size);
	m_sprite_rest->SetAnchorPoint({0.5f, 0.5f});

	// 敵の残数
	for (size_t i = 0; i < m_sprites_remaining_enemy.size(); ++i) {
		m_sprites_remaining_enemy[i].reset(Sprite::Create(TextureManager::Load("Image/GameScene/numbers.png"), Vector2{0.0f, 0.0f}));
		Vector2 position = {m_sprite_remaining_pos.x + static_cast<float>(i) * m_sprite_remaining_interval, m_sprite_remaining_pos.y};
		m_sprites_remaining_enemy[i]->SetPosition(position);
		m_sprites_remaining_enemy[i]->SetSize(m_sprite_remaining_size);
		m_sprites_remaining_enemy[i]->SetAnchorPoint({0.5f, 0.5f});
	}

	// ポーズ
	m_pause.Initialize(m_input.get());
	m_sprite_pause_button.reset(Sprite::Create(TextureManager::Load("Image/GameScene/pause_button.png"), m_sprite_pause_button_pos));
	m_sprite_pause_button->SetSize(m_sprite_pause_button_size);
	m_sprite_pause_button->SetAnchorPoint({0.5f, 0.5f});

	//=========================================================
	// effect
	//=========================================================

	/*--- ワイプ ---*/

	m_wipe = std::make_unique<WipeManager>();
	m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_OUT, m_wipe_duration, TextureManager::Load("white1x1.png"));
}

void GameScene::Update() {
	// 入力状態を更新
	m_input->Update();

	// 状態遷移
	ChangeState();
	UpdateState();

	// imgui操作
	ControlImGui();

	// ワイプを更新
	m_wipe->Update();

	if (m_kill_count >= m_wave_data.enemy_count && m_enemies.empty()) {
		++m_wave_data.id; // 次のウェーブへ
		m_spawned_count = 0;
		m_kill_count = 0; // 次のウェーブ移行判定に備えてリセット

		// ウェーブIDからウェーブのデータを作る
		m_wave_data = CreateWave();
	}

	const uint32_t remaining = m_wave_data.enemy_count > m_kill_count ? m_wave_data.enemy_count - m_kill_count : 0u;
	const uint32_t clamped = std::min(remaining, 99u);
	const uint32_t digits[2] = {clamped / 10u, clamped % 10u};

	for (size_t i = 0; i < m_sprites_remaining_enemy.size(); ++i) {
		if (!m_sprites_remaining_enemy[i]) {
			continue;
		}

		const float src_x = CalcDigit(digits[i]);
		m_sprites_remaining_enemy[i]->SetTextureRect({src_x, 0.0f}, {k_digit_cell_size, k_digit_cell_size});
	}

	// カメラを更新
	UpdateCamera();

	// ゲームオブジェクトの更新処理が終わってから当たり判定
	CheckCollisions();

#ifdef DEVELOP
	if (m_axis) {
		// 軸表示を更新
		m_axis->Update();
	}
#endif
}

void GameScene::Draw() {
	DrawModel();
	DrawSprite();

#ifdef DEVELOP
	if (m_axis) {
		// 軸表示を描画
		m_axis->Draw();
	}
#endif
}

void GameScene::Exit() {
#ifdef DEVELOP
	if (m_axis) {
		AxisIndicator::Terminate();
	}
#endif
}

void GameScene::UpdateCamera() {
#ifdef DEVELOP
	// デバッグカメラを有効化するか
	if (m_input->IsTrigger(Action::DEBUG)) {
		m_is_debug_camera_enabled = !m_is_debug_camera_enabled;
	}

	// デバッグカメラが有効なら
	if (m_is_debug_camera_enabled) {
		m_debug_camera->Update();
		m_camera.matView = m_debug_camera->GetCamera().matView;
		m_camera.matProjection = m_debug_camera->GetCamera().matProjection;
		m_camera.TransferMatrix();

		// デバッグカメラのデータを使用するのでリターンする
		return;
	}
#endif

	m_camera.UpdateMatrix();
}

void GameScene::DrawModel() {
	Model::PreDraw();
	m_skysphere->Draw(&m_camera);
	m_ground->Draw(&m_camera);
	Model::PreDraw();

	Model::PreDraw(Model::CullingMode::kNone);
	m_wall->Draw(&m_camera);
	Model::PreDraw();

	Model::PreDraw();
	m_player->Draw(&m_camera);

	for (const auto& enemy : m_enemies) {
		if (enemy) {
			enemy->Draw(&m_camera);
		}
	}
	Model::PostDraw();
}

void GameScene::DrawSprite() {
	// モデル描画前処理
	Sprite::PreDraw();
	//-------------------------

	m_sprite_rest->Draw();
	for (const auto& sprite : m_sprites_remaining_enemy) {
		if (sprite) {
			sprite->Draw();
		}
	}

	for (int i = 0; i < m_player->GetLife(); ++i) {
		m_sprites_player_life[i]->Draw();
	}

	// ポーズ
	if (m_state == State::PAUSE) {
		m_pause.Draw();
	}
	m_sprite_pause_button->Draw();

	// ワイプ(最前面に描画)
	m_wipe->Draw();

	//-------------------------
	// モデル描画後処理
	Sprite::PostDraw();
}

void GameScene::ControlImGui() {
// ゲームシーンのImGui操作はここに集約する
#ifdef USE_IMGUI
	ImGui::Begin("GameScene");
	if (ImGui::CollapsingHeader("Common")) {
		// 敵のスポーン
		if (ImGui::Button("Enemy Spawn")) {
			for (const auto& enemy : m_enemies) {
				if (!enemy || !enemy->IsAlive()) {
					enemy->Spawn();
					break;
				}
			}
		}

		ImGui::Text("kill count : %d", m_kill_count);
		ImGui::Text("spawned count : %d", m_spawned_count);

		if (ImGui::TreeNode("wave")) {
			ImGui::Text("id : %d", m_wave_data.id);
			ImGui::TreePop();
		}
	}

	m_camera_controller->ControlImGui();
	m_wall->ControlImGui();
	m_player->ControlImGui();

	m_pause.ControllImGui();
	ImGui::End();
#endif
}

void GameScene::ChangeState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		if (m_wipe->IsFinished()) {
			m_state = GAME;
		}
		break;
	case GAME:
		if (m_input->IsTrigger(Action::PAUSE)) {
			// ポーズへ
			m_state = PAUSE;
		}

		if (m_wave_data.id >= 3 && m_spawned_count >= m_wave_data.enemy_count && m_kill_count >= m_wave_data.enemy_count && m_enemies.empty()) {
			m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_IN, m_wipe_duration, TextureManager::Load("white1x1.png"));
			m_state = CLOSING;
		}

		if (!m_player->IsAlive()) {
			m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_IN, m_wipe_duration, TextureManager::Load("white1x1.png"));
			m_state = CLOSING;
		}
		break;
	case PAUSE:
		if (m_input->IsTrigger(Action::PAUSE)) {
			// 再開
			m_state = GAME;
		}

		if (m_input->IsTrigger(Action::DECIDE)) {
			//ポーズで選択したメニューを決定する
			ConfirmPauseMenu();
		}
		break;
	case CLOSING:
		if (m_wipe->IsFinished()) {
			RequestSceneChange(m_next_scene);
		}
		break;
	}
}

void GameScene::UpdateState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		break;
	case GAME:
		UpdateGameObjects();
		// カメラコントローラーを更新
		m_camera_controller->Update();
		break;
	case PAUSE:
		m_pause.Update();
		break;
	case CLOSING:
		break;
	}
}

void GameScene::UpdateGameObjects() {
	//プレイヤーを更新
	m_player->Update();

	SpawnEnemy();
	for (const auto& enemy : m_enemies) {
		if (enemy) {
			enemy->ApprochTarget(m_player->GetWorldTransform().translation_);
			enemy->Update();
		}
	}
	// 撃破したら配列から削除
	std::erase_if(m_enemies, [](const std::unique_ptr<Enemy>& enemy) {
		if (!enemy->IsAlive()) {
			return true;
		}
		return false;
	});
}

void GameScene::CheckCollisions() {
	/*--- 弾と敵 ---*/

	for (size_t bullet_index = 0; bullet_index < m_player->GetMaxBullet(); ++bullet_index) {
		Bullet* bullet = m_player->GetBullet(bullet_index);
		if (!bullet || !bullet->IsAlive()) {
			continue;
		}

		for (const auto& enemy : m_enemies) {
			if (!enemy || !enemy->IsAlive()) {
				continue;
			}

			if (Collision::IsCollision(enemy->GetOBB(), bullet->GetSphere())) {
				bullet->OnCollision();
				enemy->OnCollision();

				++m_kill_count;
				break;
			}
		}
	}

	/*--- プレイヤーと敵 ---*/

	for (const auto& enemy : m_enemies) {
		if (!enemy || !enemy->IsAlive()) {
			continue;
		}

		if (Collision::IsCollision(m_player->GetOBB(), enemy->GetOBB())) {
			m_player->OnCollision();
		}
	}

	m_player->OnWall(m_wall->GetOBB());
}

GameScene::WaveData GameScene::CreateWave() {
	WaveData wave_data{};

	switch (m_wave_data.id) {
	case 1:
		wave_data.enemy_count = 10;
		break;
	case 2:
		wave_data.enemy_count = 20;
		break;
	case 3:
		wave_data.enemy_count = 30;
		break;
	}

	wave_data.id = m_wave_data.id;
	return wave_data;
}

void GameScene::SpawnEnemy() {
	if (m_spawned_count >= m_wave_data.enemy_count) {
		return;
	}

	m_enemy_spawn_timer = std::clamp(m_enemy_spawn_timer - Time::GetInstance()->GetDeltaTime(), 0.0f, m_enemy_spawn_cool_time);
	if (m_enemy_spawn_timer <= 0.0f) {
		// 敵を初期化してスポーンさせる
		auto enemy = std::make_unique<Enemy>();
		enemy->Initialize();
		enemy->Spawn();

		// スポーンした敵を配列に追加してスポーンした数をカウント
		m_enemies.push_back(std::move(enemy));
		++m_spawned_count;
		// 次のスポーンの間隔を設定
		m_enemy_spawn_timer = m_enemy_spawn_cool_time;
	}
}

void GameScene::ConfirmPauseMenu() {
	switch (m_pause.GetMenu()) {
		using enum Pause::MenuItem;
	case RESUME:
		// 再開
		m_state = State::GAME;
		break;
	case RETRY:
		// 再入場
		Enter();
		m_state = State::OPENING;
		break;
	case TITLEBACK:
		// タイトルに戻る
		m_next_scene = SceneType::SCENE_TITLE;
		m_state = State::CLOSING;
		break;
	case COUNT:
	default:
		break;
	}
}
