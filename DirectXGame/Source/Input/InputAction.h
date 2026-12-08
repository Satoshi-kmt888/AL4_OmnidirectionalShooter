#pragma once

#include <array>
#include <cstdint>
#include <math/Vector2.h>
#include <vector>
#include <Windows.h>
#include <Xinput.h>

namespace KamataEngine {
class Input;
}

/// <summary>
///
/// </summary>
enum class Action {
	DEBUG,  // デバッグ切り替え
	DECIDE, // 決定
	CANCEL, // キャンセル
	PAUSE,  // ポーズ

	UP,
	DOWN,
	LEFT,
	RIGHT,

	ATTACK, // 攻撃

	COUNT,
};

/// <summary>
/// 入力デバイス
/// </summary>
enum class InputDevice {
	KEYBOARD,
	MOUSE,
	PAD,
};

struct InputBinding {
	InputDevice device;
	int32_t code;
};

/// <summary>
/// 入力による動作
/// </summary>
class InputAction {
public:
	//=========================================================
	// public methods
	//=========================================================

	InputAction();
	~InputAction();

	void Register();
	void Update();

	bool IsPress(Action action) const;
	bool IsTrigger(Action action) const;
	bool IsRelease(Action action) const;
	bool IsAxisTrigger(Action action) const;

	const KamataEngine::Vector2& GetMoveAxis() const { return m_move_axis; }

private:
	//=========================================================
	// private methods
	//=========================================================

	void AddBinding(Action action, const InputBinding& binding);

	//=========================================================
	// private variables
	//=========================================================

	static constexpr size_t k_action_count = static_cast<size_t>(Action::COUNT);
	static constexpr float k_axis_trigger_threshold = 0.5f;

	std::array<bool, k_action_count> m_current_state{};
	std::array<bool, k_action_count> m_previous_state{};

	std::array<std::vector<InputBinding>, k_action_count> m_bindings;

	KamataEngine::Vector2 m_move_axis{};
	KamataEngine::Vector2 m_pre_move_axis{};
};
