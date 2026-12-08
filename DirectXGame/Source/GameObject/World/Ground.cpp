#include "Ground.h"

#include "Math/MathUtility.h"

#include <3d/Model.h>
#include <cassert>

using namespace KamataEngine;

Ground::Ground() = default;

Ground::~Ground() = default;

void Ground::Initialize(Model* model) {
	// モデルデータを受け取る
	assert(model);
	m_model = model;

	// ワールド変換データを初期化して更新(ループ内でワールド変換データを変えないため)
	m_world_transform.Initialize();
	MathUtility::UpdateWorldTransform(m_world_transform);
}

void Ground::Draw(const Camera* camera) { m_model->Draw(m_world_transform, *camera); }
