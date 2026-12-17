#pragma once
#include <Math/MathUtils.h>
#include <Math/Vector4.h>
#include <Math/Vector3.h>
#include <Math/Vector2.h>

enum class FadeType {
	None = 0, // フェードしない
	Alpha = 1, // 透明度で消える
	ScaleShrink = 2, // 寿命末期で急速に縮む
};

struct Particle {
	EulerTransform transform;
	Vector3 velocity;
	Vector4 color;
	float lifeTime;
	float currentTime;
	bool isAlive;
	Vector3 initialScale; // 生成時のスケールを保持
	float shrinkStart; // 縮小開始時間 (0.0f - 1.0f)
	FadeType fadeType = FadeType::Alpha; // デフォルトをAlphaに
	bool isBillboard;

	// 方向付き発生の向き
	bool orientToDirection = false;
	Vector3 orientDir{0.0f, 0.0f, 1.0f};

	// Curve / Gradient 用の基準値(直接減衰させると誤差が溜まる)
	Vector3 baseScale; // 生成時のスケール（sizeCurve の基準）
	Vector4 baseColor; // 生成時のカラー

	// 回転の速さ[rad/s]。毎フレーム transform.rotate に足す
	Vector3 angularVelocity{0.0f, 0.0f, 0.0f};
	// 粒ごとの乱数(0〜1)。ノイズの読み出し位置をずらして、同じ模様の粒が並ばないようにする
	float seed = 0.0f;
};
