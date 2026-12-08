#include "ClearScene.h"

#include "Input/InputAction.h"
#include "Wipe/WipeManager.h"

#include <2d/Sprite.h>
#include <base/TextureManager.h>

using namespace KamataEngine;

ClearScene::ClearScene() = default;

ClearScene::~ClearScene() = default;

void ClearScene::Enter() {
	// 入力
	m_input = std::make_unique<InputAction>();
	m_input->Register();

	// 背景
	m_sprite_background.reset(Sprite::Create(TextureManager::Load("Image"), Vector2{0.0f, 0.0f}));
	m_sprite_background->SetSize(m_sprite_background_size);

	// 再戦
	m_sprite_retry.reset(Sprite::Create(TextureManager::Load("Image/GameScene/retry.png"), m_sprite_retry_pos));
	m_sprite_retry->SetSize(k_base_menu_sprite_size);

	// タイトルバック
	m_sprite_titleback.reset(Sprite::Create(TextureManager::Load("Image/GameScene/title.png"), m_sprite_titleback_pos));
	m_sprite_titleback->SetSize(k_base_menu_sprite_size);

	ApplyMenuVisuals();

	// ワイプ
	m_wipe = std::make_unique<WipeManager>();
	m_wipe->Start(WipeType::TYPE_GRID, WipeState::STATE_FADE_OUT, k_wipe_duration, TextureManager::Load("white1x1.png"));
}

void ClearScene::Update() {
	ChangeState();
	UpdateState();
}

void ClearScene::Draw() {}

void ClearScene::Exit() {}

void ClearScene::ChangeState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		if (m_wipe->IsFinished()) {
			m_state = MAIN;
		}
		break;
	case MAIN:
		if (m_input->IsTrigger(Action::DECIDE)) {
			m_state = CLOSING;
		}
		break;
	case CLOSING:
		if (!m_wipe->IsFinished()) {
			return;
		}

		if (m_menu == MenuItem::RETRY) {
			m_next_scene = SceneType::GAME;
		} else if (m_menu == MenuItem::TITLEBACK) {
			m_next_scene = SceneType::TITLE;
		}

		RequestSceneChange(m_next_scene);
		break;
	}
}

void ClearScene::UpdateState() {
	switch (m_state) {
		using enum State;
	case OPENING:
		break;
	case MAIN:
		UpdateSelectionMenu();
		ApplyMenuVisuals();
		break;
	case CLOSING:
		break;
	}
}

void ClearScene::UpdateSelectionMenu() {
	const MenuItem pre_menu = m_menu;
	if (m_input->IsTrigger(Action::UP) || m_input->IsAxisTrigger(Action::UP)) {
		m_menu = MenuItem::RETRY;
	} else if (m_input->IsTrigger(Action::DOWN) || m_input->IsAxisTrigger(Action::DOWN)) {
		m_menu = MenuItem::TITLEBACK;
	}

	if (m_menu != pre_menu) {
		ApplyMenuVisuals();
	}
}

void ClearScene::ApplyMenuVisuals() {
	// メニュー選択時のスプライトの見た目適用
	auto apply_style = [&](Sprite* sprite, bool is_selected) {
		if (!sprite) {
			return;
		}

		// 選択中のスプライトの不透明度を上げる
		const float alpha = is_selected ? k_selected_alpha : k_unselected_alpha;
		auto color = sprite->GetColor();
		color.w = alpha;
		sprite->SetColor(color);
	};

	apply_style(m_sprite_retry.get(), m_menu == MenuItem::RETRY);         // 再戦
	apply_style(m_sprite_titleback.get(), m_menu == MenuItem::TITLEBACK); // タイトルに戻る
}
