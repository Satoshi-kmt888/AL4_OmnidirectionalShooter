#pragma once

#include <math/Vector2.h>
#include <math/Vector4.h>
#include <memory>

namespace KamataEngine {
class Sprite;
}

class InputAction;

/// <summary>
/// ポーズ画面の描画とポーズ後のメニュー選択(決定はシーン側)
/// </summary>
class Pause {
public:
	// メニュー
	enum class MenuItem {
		RESUME,    // 再開
		RETRY,     // 再選
		TITLEBACK, // タイトルバック

		COUNT,
	};

	//=========================================================
	// public methods
	//=========================================================

	Pause();
	~Pause();

	void Initialize(InputAction* input);
	void Update();
	void Draw();

	void ControllImGui();

	//=========================================================
	// accessor
	//=========================================================

	MenuItem GetMenu() const { return m_menu; }

private:
	//=========================================================
	// private methods
	//=========================================================

	void UpdateSelectionMenu();
	void ApplyMenuVisuals() const;

	//=========================================================
	// private variables
	//=========================================================

	// 入力
	InputAction* m_input = nullptr;

	// メニュー
	MenuItem m_menu = MenuItem::RESUME;

	// 画面全体を覆う薄く黒い背景
	std::unique_ptr<KamataEngine::Sprite> m_sprite_background;
	KamataEngine::Vector2 m_sprite_background_size = {1280.0f, 720.0f};
	const KamataEngine::Vector4 k_sprite_background_color = {0.0f, 0.0f, 0.0f, 0.6f};

	// メニューを配置する枠
	std::unique_ptr<KamataEngine::Sprite> m_sprite_frame;
	KamataEngine::Vector2 m_sprite_frame_pos = {640.0f, 360.0f};
	KamataEngine::Vector2 m_sprite_frame_size = {480.0f, 480.0f};
	KamataEngine::Vector4 m_sprite_frame_color = {1.0f, 1.0f, 1.0f, 1.0f};

	/*--- メニューUI ---*/

	float k_menu_interval = 100.0f;                                          // メニュー同士の間隔
	const KamataEngine::Vector2 k_base_menu_sprite_size = {384.0f, 128.0f}; // メニューUIスプライトの基礎サイズをすべてこのサイズに統一する
	// α値
	const float k_selected_alpha = 1.0f;
	const float k_unselected_alpha = 0.6f;

	// 再開
	std::unique_ptr<KamataEngine::Sprite> m_sprite_resume;
	KamataEngine::Vector2 m_sprite_resume_pos = {640.0f, 360.0f};

	// 再戦
	std::unique_ptr<KamataEngine::Sprite> m_sprite_retry;
	KamataEngine::Vector2 m_sprite_retry_pos = {640.0f, 360.0f};

	// タイトルバック
	std::unique_ptr<KamataEngine::Sprite> m_sprite_titleback;
	KamataEngine::Vector2 m_sprite_titleback_pos = {640.0f, 360.0f};
};
