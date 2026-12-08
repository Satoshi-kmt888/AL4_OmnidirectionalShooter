#pragma once

#include "IScene.h"

#include <math/Vector2.h>
#include <math/Vector4.h>
#include <memory>

namespace KamataEngine {
class Sprite;
}

class InputAction;
class WipeManager;

/// <summary>
/// タイトルシーン
/// </summary>
class TitleScene : public IScene {
public:
	// 状態
	enum class State {
		OPENING,
		MAIN,
		CLOSING,
	};

	// メニュー
	enum class MenuItem {
		START, // 開始
		QUIT,  // 終了
	};

	//=========================================================
	// public methods
	//=========================================================

	TitleScene();
	~TitleScene() override;

	void Enter() override;
	void Update() override;
	void Draw() override;
	void Exit() override;

private:
	//=========================================================
	// private methods
	//=========================================================

	void ControlImGui();

	// 状態管理
	void ChangeState();
	void UpdateState();

	// メニュー選択
	void UpdateSelectionMenu();
	void ApplyMenuVisuals() const;

	//=========================================================
	// private variables
	//=========================================================

	// 状態
	State m_state = State::OPENING;
	// メニュー
	MenuItem m_menu = MenuItem::START;

	// 入力管理
	std::unique_ptr<InputAction> m_input;

	// 背景
	std::unique_ptr<KamataEngine::Sprite> m_sprite_background;
	KamataEngine::Vector2 m_sprite_background_size = {1280.0f, 720.0f};

	// タイトルロゴ
	std::unique_ptr<KamataEngine::Sprite> m_sprite_title;
	KamataEngine::Vector2 m_sprite_title_pos = {640.0f, 360.0f};
	KamataEngine::Vector2 m_sprite_title_size = {640.0f, 160.0f};

	/*--- 演出 ---*/

	// ワイプ
	std::unique_ptr<WipeManager> m_wipe;
	float m_wipe_duration = 0.8f;

	/*--- UI ---*/

#pragma region 選択UI
	// スケール
	const KamataEngine::Vector2 k_base_menu_sprite_size = {256.0f, 128.0f}; // 選択UIスプライトの基礎サイズをすべてこのサイズに統一する
	const float k_selected_scale = 1.2f;
	const float k_unselected_scale = 1.0f;
	// α値
	const float k_selected_alpha = 1.0f;
	const float k_unselected_alpha = 0.6f;

	// 開始
	std::unique_ptr<KamataEngine::Sprite> m_sprite_start;
	KamataEngine::Vector2 m_sprite_start_pos = {1100.0f, 520.0f};

	// 終了
	std::unique_ptr<KamataEngine::Sprite> m_sprite_quit;
	KamataEngine::Vector2 m_sprite_quit_pos = {1100.0f, 620.0f};
#pragma endregion
};