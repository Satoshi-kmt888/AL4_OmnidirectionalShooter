#include "TitleScene.h"

#include "Game.h"
#include "Input/InputAction.h"
#include "Math/MathUtility.h"
#include "Wipe/WipeManager.h"

#include <2d/Sprite.h>
#include <base/Texturemanager.h>
#include <imgui.h>

using namespace KamataEngine;
using namespace MathUtility;

namespace {
// 中央アンカーポイント
constexpr Vector2 k_center_anchor_point = {0.5f, 0.5f};
} // namespace

TitleScene::TitleScene() = default;

TitleScene::~TitleScene() = default;

void TitleScene::Enter() {
	// 入力
	m_input = std::make_unique<InputAction>();
	m_input->Register();

	m_sprite_background.reset(Sprite::Create(TextureManager::Load("Image/TitleScene/title_background.png"), Vector2{0.0f, 0.0f}));
	m_sprite_background->SetSize(m_sprite_background_size);

	// タイトルロゴを画面中央に配置
	m_sprite_title.reset(Sprite::Create(TextureManager::Load("Image/TitleScene/game_title.png"), m_sprite_title_pos));
	m_sprite_title->SetSize(m_sprite_title_size);
	m_sprite_title->SetAnchorPoint(k_center_anchor_point);

	//=========================================================
	// UI
	//=========================================================

	// 開始
	m_sprite_start.reset(Sprite::Create(TextureManager::Load("Image/TitleScene/start.png"), m_sprite_start_pos));
	m_sprite_start->SetSize(k_base_menu_sprite_size);
	m_sprite_start->SetAnchorPoint(k_center_anchor_point);

	// 終了
	m_sprite_quit.reset(Sprite::Create(TextureManager::Load("Image/TitleScene/quit.png"), m_sprite_quit_pos));
	m_sprite_quit->SetSize(k_base_menu_sprite_size);
	m_sprite_quit->SetAnchorPoint(k_center_anchor_point);

	ApplyMenuVisuals();

	//=========================================================
	// Effect
	//=========================================================

	// ワイプを生成して開始する
	m_wipe = std::make_unique<WipeManager>();
	m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_OUT, m_wipe_duration, TextureManager::Load("white1x1.png"));
}

void TitleScene::Update() {
	// 入力状態を更新
	m_input->Update();
	ControlImGui();

	// 状態の遷移と更新
	ChangeState();
	UpdateState();
}

void TitleScene::Draw() {
	// スプライト描画前処理
	Sprite::PreDraw();
	//-------------------------

	// 背景(最背面に描画)
	m_sprite_background->Draw();

	// タイトルロゴ
	if (m_sprite_title) {
		m_sprite_title->Draw();
	}

	// 開始・終了UI
	m_sprite_start->Draw();
	m_sprite_quit->Draw();

	// ワイプ(最前面に描画)
	m_wipe->Draw();

	//-------------------------
	// スプライト描画後処理
	Sprite::PostDraw();
}

void TitleScene::Exit() {
	// スプライトをリセット
	m_sprite_quit.reset();
	m_sprite_start.reset();
	m_sprite_title.reset();
	m_sprite_background.reset();

	// 入力管理インスタンスをリセット
	m_input.reset();
}

void TitleScene::ControlImGui() {
#ifdef USE_IMGUI
	ImGui::Begin("TitleScene");

	ImGui::End();
#endif
}

void TitleScene::ChangeState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		if (m_wipe->IsFinished()) {
			m_state = MAIN;
		}
		break;
	case MAIN:
		if (m_input->IsTrigger(Action::DECIDE)) {
			m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_IN, m_wipe_duration, TextureManager::Load("white1x1.png"));
			m_state = CLOSING;
		}
		break;
	case CLOSING:
		if (!m_wipe->IsFinished()) {
			return;
		}

		if (m_menu == MenuItem::START) {
			// ゲームシーンに移行
			RequestSceneChange(SceneType::GAME);
		} else if (m_menu == MenuItem::QUIT) {
			// ゲームを終了
			Game::IsFinish(true);
		}
		break;
	}
}

void TitleScene::UpdateState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		m_wipe->Update();
		break;
	case MAIN:
		UpdateSelectionMenu();
		break;
	case CLOSING:
		m_wipe->Update();
		break;
	}
}

void TitleScene::UpdateSelectionMenu() {
	const MenuItem pre_menu = m_menu;
	if (m_input->IsTrigger(Action::UP) || m_input->IsAxisTrigger(Action::UP)) {
		m_menu = MenuItem::START;
	} else if (m_input->IsTrigger(Action::DOWN) || m_input->IsAxisTrigger(Action::DOWN)) {
		m_menu = MenuItem::QUIT;
	}

	if (m_menu != pre_menu) {
		ApplyMenuVisuals();
	}
}

void TitleScene::ApplyMenuVisuals() const {
	// メニュー選択時のスプライトの見た目適用
	auto apply_style = [&](Sprite* sprite, bool is_selected) {
		if (!sprite) {
			return;
		}

		// 選択中のスプライトを大きくする
		const float scale = is_selected ? k_selected_scale : k_unselected_scale;
		sprite->SetSize(Vector2{k_base_menu_sprite_size.x * scale, k_base_menu_sprite_size.y * scale});

		// 選択中のスプライトの不透明度を上げる
		const float alpha = is_selected ? k_selected_alpha : k_unselected_alpha;
		auto color = sprite->GetColor();
		color.w = alpha;
		sprite->SetColor(color);
	};

	apply_style(m_sprite_start.get(), m_menu == MenuItem::START); // 開始
	apply_style(m_sprite_quit.get(), m_menu == MenuItem::QUIT);   // 終了
}