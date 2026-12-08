#pragma once

#include "IScene.h"

#include <math/Vector2.h>
#include <memory>

namespace KamataEngine {
class Sprite;
}

class InputAction;
class WipeManager;

/// <summary>
/// クリアシーン
/// </summary>
class ClearScene : public IScene {
public:
	// 状態
	enum class State {
		OPENING,
		MAIN,
		CLOSING,
	};

	// メニュー
	enum class MenuItem {
		RETRY,
		TITLEBACK,
	};

	//=========================================================
	// public methods
	//=========================================================

	ClearScene();
	~ClearScene() override;

	void Enter() override;
	void Update() override;
	void Draw() override;
	void Exit() override;

private:
	//=========================================================
	// private methods
	//=========================================================

	void ChangeState();
	void UpdateState();

	void UpdateSelectionMenu();
	void ApplyMenuVisuals();

	//=========================================================
	// private variables
	//=========================================================

	// 入力
	std::unique_ptr<InputAction> m_input;

	//状態
	State m_state = State::OPENING;

	SceneType m_next_scene = SceneType::TITLE;

	// メニュー
	MenuItem m_menu = MenuItem::TITLEBACK;

	// 背景
	std::unique_ptr<KamataEngine::Sprite> m_sprite_background;
	KamataEngine::Vector2 m_sprite_background_size = {1280.0f, 720.0f};

	//ワイプ
	std::unique_ptr<WipeManager> m_wipe;
	const float k_wipe_duration = 0.8f;

	const KamataEngine::Vector2 k_base_menu_sprite_size = {256.0f, 128.0f}; // 選択UIスプライトの基礎サイズをすべてこのサイズに統一する

	// α値
	const float k_selected_alpha = 1.0f;
	const float k_unselected_alpha = 0.6f;

	// 再戦
	std::unique_ptr<KamataEngine::Sprite> m_sprite_retry;
	KamataEngine::Vector2 m_sprite_retry_pos = {};

	// タイトルバック
	std::unique_ptr<KamataEngine::Sprite> m_sprite_titleback;
	KamataEngine::Vector2 m_sprite_titleback_pos = {};
};
