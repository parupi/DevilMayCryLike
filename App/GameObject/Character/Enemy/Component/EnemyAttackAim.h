#pragma once
#include <Math/Vector3.h>
#include "GameObject/Effect/AttackTelegraph.h"

class Enemy;

/// <summary>
/// 攻撃の狙い(体の向きと突進の進路)を予兆を出した場所に固定する
/// </summary>
class EnemyAttackAim {
public:
	/// <summary>
	/// 攻撃の開始時に呼ぶ(params は配置スケールを掛けた後のもの)
	/// </summary>
	void Begin(Enemy& enemy, const AttackTelegraphParams& params, bool rush);

	/// <summary>予備動作の間、毎フレーム呼ぶ</summary>
	void Aim(Enemy& enemy, float progress);

	/// <summary>
	/// 振り始めに呼ぶ
	/// </summary>
	void Lock(Enemy& enemy);
	bool IsLocked() const { return phase_ == Phase::Locked; }

	/// <summary>
	/// 固定した正面へ体を進める
	/// </summary>
	void Rush(Enemy& enemy, float speed, float rushTime, float deltaTime);

	/// <summary>
	/// 攻撃の終わり・中断で呼ぶ
	/// </summary>
	void Finish(Enemy& enemy);

private:
	enum class Phase {
		Idle, // 攻撃していない
		Aiming, // 予備動作中。予兆を出しながら敵と一緒に回る
		Locked, // 振り始めた後。場所と向きは固定
	};

	void SetAim(const Vector3& origin, const Vector3& forward);
	// 帯の予兆を「体が走り抜ける道」として扱うか
	bool SweepsRect() const { return rush_ && params_.shape == TelegraphShape::Rect; }
	// 固定した基準点から、体が正面へ進んだ距離[m]
	float GetTravel(Enemy& enemy) const;
	// 体の厚みの半分[m]。帯の手前の端（forwardOffset）を体の後ろ端とみなして求める
	float GetRushHalfDepth() const;
	// 体の前端が帯の奥の端へ届くまでに進む距離[m]
	float GetRushMaxTravel() const;

	AttackTelegraphParams params_;
	bool rush_ = false;
	Phase phase_ = Phase::Idle;

	Vector3 origin_{}; // 予兆の基準点（敵の足元。Y は地面の高さ）
	Vector3 forward_{0.0f, 0.0f, 1.0f}; // 予兆の正面（水平・単位ベクトル）
};
