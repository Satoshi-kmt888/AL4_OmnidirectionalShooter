#include "Wall.h"

#include "Math/MathUtility.h"

#include <3d/Model.h>
#include <cassert>
#include <imgui.h>

using namespace KamataEngine;
using namespace MathUtility;

Wall::Wall() = default;

Wall::~Wall() = default;

void Wall::Initialize(Model* model) {
	assert(model);
	m_model = model;

	m_world_transform.Initialize();
	m_world_transform.scale_ = {m_extent, m_height, m_extent};
	UpdateWorldTransform(m_world_transform);
}

void Wall::Draw(const Camera* camera) { m_model->Draw(m_world_transform, *camera); }

void Wall::ControlImGui() {
#ifdef USE_IMGUI
	if (!ImGui::CollapsingHeader("Wall")) {
		return;
	}

	// 広さを調整
	ImGui::DragFloat("extent", &m_extent, 0.1f);
	// 高さを調整
	ImGui::DragFloat("height", &m_height, 0.1f);

	m_world_transform.scale_ = {m_extent, m_height, m_extent};
	UpdateWorldTransform(m_world_transform);
#endif
}
