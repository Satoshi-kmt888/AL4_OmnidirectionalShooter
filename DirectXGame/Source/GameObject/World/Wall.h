#pragma once

#include "Geometry/OBB.h"

#include <3d/WorldTransform.h>

namespace KamataEngine {
class Camera;
class Model;
} // namespace KamataEngine

/// <summary>
/// 壁
/// </summary>
class Wall {
public:
	//=========================================================
	// public methods
	//=========================================================

	Wall();
	~Wall();

	void Initialize(KamataEngine::Model* model);
	void Draw(const KamataEngine::Camera* camera);

	void ControlImGui();

	OBB GetOBB() const;

private:
	//=========================================================
	// private variables
	//=========================================================

	// モデル
	KamataEngine::Model* m_model = nullptr;
	// ワールド変換データ
	KamataEngine::WorldTransform m_world_transform{};

	// 広さ
	float m_extent = 100.0f;
	// 高さ
	float m_height = 4.2f;
};
