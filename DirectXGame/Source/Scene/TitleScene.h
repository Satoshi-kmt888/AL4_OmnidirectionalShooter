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
/// タイトルシーン
/// </summary>
class TitleScene : public IScene {
public:
	// 状態
	enum class State {
		STATE_OPENING,
		STATE_MAIN,
		STATE_CLOSING,
	};

	enum class Select {
		START,
		QUIT,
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

	void DrawModel();
	void DrawSprite();

	void ControlImGui();

	void ChangeState();

	//=========================================================
	// private variables
	//=========================================================

	State m_state = State::STATE_OPENING;

	std::unique_ptr<InputAction> m_input;

	Select m_select = Select::QUIT;
	size_t m_select_num = 0;

	/*--- 演出 ---*/

	// ワイプ
	std::unique_ptr<WipeManager> m_wipe;
	float m_wipe_duration = 0.8f;

	/*--- UI ---*/

	//開始
	std::unique_ptr<KamataEngine::Sprite> m_sprite_start;
	KamataEngine::Vector2 m_sprite_start_pos = {1100.0f, 550.0f};
	KamataEngine::Vector2 m_sprite_start_size = {256.0f, 128.0f};

	//終了
	std::unique_ptr<KamataEngine::Sprite> m_sprite_quit;
	KamataEngine::Vector2 m_sprite_quit_pos = {1100.0f, 630.0f};
	KamataEngine::Vector2 m_sprite_quit_size = {256.0f, 128.0f};
};
