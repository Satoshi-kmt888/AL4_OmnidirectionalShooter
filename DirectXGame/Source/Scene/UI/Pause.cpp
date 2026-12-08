#define NOMINMAX
#include "Pause.h"

#include <Input/InputAction.h>

#include <2d/Sprite.h>
#include <algorithm>
#include <base/TextureManager.h>
#include <imgui.h>

using namespace KamataEngine;

namespace {
// 中央アンカーポイント
constexpr Vector2 k_center_ancor_point = {0.5f, 0.5f};
} // namespace

Pause::Pause() = default;

Pause::~Pause() = default;

void Pause::Initialize(InputAction* input) {
	// 入力クラスのデータを受け取る
	m_input = input;

	// 薄く黒い背景
	m_sprite_background.reset(Sprite::Create(TextureManager::Load("white1x1.png"), Vector2{0.0f, 0.0f}));
	m_sprite_background->SetSize(m_sprite_background_size);
	m_sprite_background->SetColor(k_sprite_background_color);

	// メニューを配置する枠
	m_sprite_frame.reset(Sprite::Create(TextureManager::Load("white1x1.png"), m_sprite_frame_pos));
	m_sprite_frame->SetSize(m_sprite_frame_size);
	m_sprite_frame->SetColor(m_sprite_frame_color);
	m_sprite_frame->SetAnchorPoint(k_center_ancor_point);

	// 再開
	m_sprite_resume.reset(Sprite::Create(TextureManager::Load("Image/GameScene/resume.png"), m_sprite_resume_pos));
	m_sprite_resume->SetPosition(Vector2{m_sprite_retry_pos.x, m_sprite_retry_pos.y - k_menu_interval});
	m_sprite_resume->SetSize(k_base_menu_sprite_size);
	m_sprite_resume->SetAnchorPoint(k_center_ancor_point);

	// 再戦
	m_sprite_retry.reset(Sprite::Create(TextureManager::Load("Image/GameScene/retry.png"), m_sprite_retry_pos));
	m_sprite_retry->SetSize(k_base_menu_sprite_size);
	m_sprite_retry->SetAnchorPoint(k_center_ancor_point);

	// タイトルバック
	m_sprite_titleback.reset(Sprite::Create(TextureManager::Load("Image/GameScene/title.png"), m_sprite_titleback_pos));
	m_sprite_titleback->SetPosition(Vector2{m_sprite_retry_pos.x, m_sprite_retry_pos.y + k_menu_interval});
	m_sprite_titleback->SetSize(k_base_menu_sprite_size);
	m_sprite_titleback->SetAnchorPoint(k_center_ancor_point);

	ApplyMenuVisuals();
}

void Pause::Update() {
	UpdateSelectionMenu();
	ApplyMenuVisuals();
}

void Pause::Draw() {
	// 薄く黒い背景(最背面に描画)
	m_sprite_background->Draw();

	// メニューを配置する枠
	m_sprite_frame->Draw();

	// メニューUI
	m_sprite_resume->Draw();
	m_sprite_retry->Draw();
	m_sprite_titleback->Draw();
}

void Pause::ControllImGui() {
#ifdef USE_IMGUI
	if (!ImGui::CollapsingHeader("Pause")) {
		return;
	}

	// メニュー同士の間隔
	ImGui::DragFloat("menu interval", &k_menu_interval, 1.0f);

	ImGui::Separator();

	// メニューを配置する枠の色
	ImGui::DragFloat2("frame size", &m_sprite_frame_size.x, 1.0f);
	m_sprite_frame->SetSize(m_sprite_frame_size);

	ImGui::Separator();
#endif
}

void Pause::UpdateSelectionMenu() {
	constexpr auto k_menu_count = static_cast<int>(MenuItem::COUNT);
	auto index = static_cast<int>(m_menu);

	if (m_input->IsTrigger(Action::UP) || m_input->IsAxisTrigger(Action::UP)) {
		index = std::max(0, index - 1);
	} else if (m_input->IsTrigger(Action::DOWN) || m_input->IsAxisTrigger(Action::DOWN)) {
		index = std::min(k_menu_count - 1, index + 1);
	}

	m_menu = static_cast<MenuItem>(index);
}

void Pause::ApplyMenuVisuals() const {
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

	apply_style(m_sprite_resume.get(), m_menu == MenuItem::RESUME);       // 再開
	apply_style(m_sprite_retry.get(), m_menu == MenuItem::RETRY);         // 再戦
	apply_style(m_sprite_titleback.get(), m_menu == MenuItem::TITLEBACK); // タイトルバック
}
