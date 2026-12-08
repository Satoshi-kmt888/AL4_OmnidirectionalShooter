#pragma once

#include "IScene.h"
#include "UI/Pause.h"

#include <2d/Sprite.h>
#include <3d/Camera.h>
#include <array>
#include <cstdint>
#include <math/Vector2.h>
#include <memory>
#include <vector>

namespace KamataEngine {
class Input;
class AxisIndicator;
} // namespace KamataEngine

class InputAction;
class DebugCamera;
class WipeManager;
class Skysphere;
class Ground;
class Wall;
class Player;
class CameraController;
class Enemy;

/// <summary>
/// ゲームシーン
/// </summary>
class GameScene : public IScene {
public:
	// 状態
	enum class State {
		OPENING,
		GAME,
		PAUSE,
		RESULT,
		CLOSING,
	};

	//=========================================================
	// public methods
	//=========================================================

	GameScene();
	~GameScene();

	void Enter() override;
	void Update() override;
	void Draw() override;
	void Exit() override;

private:
	// ウェーブごとのデータ
	struct WaveData {
		uint32_t enemy_count = 0; // 敵の数
		int id = 1;               // 何ウェーブ目か
	};

	//=========================================================
	// private methods
	//=========================================================

	// デバッグカメラを含めるカメラの更新処理
	void UpdateCamera();

	// オブジェクトごとの描画処理
	void DrawModel();  // モデル描画
	void DrawSprite(); // スプライト描画

	// ImGui操作
	void ControlImGui();

	// 状態遷移
	void ChangeState();
	void UpdateState();

	void UpdateGameObjects();

	// 当たり判定
	void CheckCollisions();

	// ウェーブの生成
	WaveData CreateWave();

	void SpawnEnemy();

	// ポーズメニューの決定
	void ConfirmPauseMenu();

	//=========================================================
	// private variables
	//=========================================================

	// 状態
	State m_state = State::OPENING;

	SceneType m_next_scene = SceneType::TITLE;

	// 入力
	std::unique_ptr<InputAction> m_input;

	// カメラ
	KamataEngine::Camera m_camera{};
	// デバッグカメラ
	std::unique_ptr<DebugCamera> m_debug_camera;
	bool m_is_debug_camera_enabled = false;

	// デバッグ用軸表示
	KamataEngine::AxisIndicator* m_axis = nullptr;

	bool m_is_win = false;

	/*--- ゲームオブジェクト ---*/

	std::unique_ptr<Skysphere> m_skysphere;
	std::unique_ptr<Ground> m_ground;
	std::unique_ptr<Wall> m_wall;
	std::unique_ptr<Player> m_player;
	std::unique_ptr<CameraController> m_camera_controller;
	std::vector<std::unique_ptr<Enemy>> m_enemies;

	/*--- 定数 ---*/

	const uint32_t k_max_enemy = 128;
	float m_enemy_spawn_cool_time = 3.0f;
	float m_enemy_spawn_timer = 0.0f;

	/*--- ウェーブ ---*/

	WaveData m_wave_data{};
	uint32_t m_spawned_count = 0; // 出現数
	uint32_t m_kill_count = 0;    // 撃破数

	/*--- 演出 ---*/

	// ワイプ
	std::unique_ptr<WipeManager> m_wipe;
	const float m_wipe_duration = 0.8f;

/*--- UI ---*/
#pragma region UI
	// プレイヤーライフ
	std::vector<std::unique_ptr<KamataEngine::Sprite>> m_sprites_player_life;
	KamataEngine::Vector2 m_sprite_player_life_pos = {48.0f, 640.0f};
	float m_sprite_player_life_pos_interval = 32.0f;
	KamataEngine::Vector2 m_sprite_player_life_size = {64.0f, 64.0f};

	// 敵の残数（分子）
	std::array<std::unique_ptr<KamataEngine::Sprite>, 2> m_sprites_remaining_enemy;
	KamataEngine::Vector2 m_sprite_remaining_pos = {940.0f, 52.0f};
	float m_sprite_remaining_interval = 48.0f;
	KamataEngine::Vector2 m_sprite_remaining_size = {64.0f, 64.0f};

	// スラッシュ（/）
	std::unique_ptr<KamataEngine::Sprite> m_sprite_slash;
	KamataEngine::Vector2 m_sprite_slash_pos = {1070.0f, 52.0f};
	KamataEngine::Vector2 m_sprite_slash_size = {48.0f, 64.0f};

	// 敵の総数（分母）
	std::array<std::unique_ptr<KamataEngine::Sprite>, 2> m_sprites_total_enemy;
	KamataEngine::Vector2 m_sprite_total_pos = {1150.0f, 52.0f};
	float m_sprite_total_interval = 32.0f;
	KamataEngine::Vector2 m_sprite_total_size = {64.0f, 64.0f};

	// ウェーブ表示（「ウェーブ」＋ 1桁数字、敵カウントのすぐ下）
	std::unique_ptr<KamataEngine::Sprite> m_sprite_wave_label;
	KamataEngine::Vector2 m_sprite_wave_label_pos = {1010.0f, 124.0f};
	KamataEngine::Vector2 m_sprite_wave_label_size = {144.0f, 64.0f};

	std::array<std::unique_ptr<KamataEngine::Sprite>, 1> m_sprites_wave;
	KamataEngine::Vector2 m_sprite_wave_pos = {1120.0f, 124.0f};
	float m_sprite_wave_interval = 48.0f;
	KamataEngine::Vector2 m_sprite_wave_size = {64.0f, 64.0f};

	// ポーズ
	Pause m_pause{};
	std::unique_ptr<KamataEngine::Sprite> m_sprite_pause_button;
	KamataEngine::Vector2 m_sprite_pause_button_pos = {180.0f, 52.0f};
	KamataEngine::Vector2 m_sprite_pause_button_size = {320.0f, 64.0f};

	int m_result_display_timer = 0;

	// 勝ち
	std::unique_ptr<KamataEngine::Sprite> m_sprite_clear;
	KamataEngine::Vector2 m_sprite_clear_pos = {640.0f, 360.0f};
	KamataEngine::Vector2 m_sprite_clear_size = {576.0f, 128.0f};

	// 負け
	std::unique_ptr<KamataEngine::Sprite> m_sprite_over;
	KamataEngine::Vector2 m_sprite_over_pos = {640.0f, 360.0f};
	KamataEngine::Vector2 m_sprite_over_size = {576.0f, 128.0f};
#pragma endregion
};