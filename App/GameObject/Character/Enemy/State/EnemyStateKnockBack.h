#pragma once
#include "World3D/Object/Object3d.h"
#include "Math/Vector3.h"
#include "GameObject/Character/CharacterStructs.h"
#include "../BaseState/EnemyStateBase.h"

class Enemy;

/// <summary>
/// 敵の被弾リアクション
/// </summary>
class EnemyStateKnockBack : public EnemyStateBase {
public:
	EnemyStateKnockBack() = default;
	~EnemyStateKnockBack() override = default;
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

	// 被弾リアクション。行動を止められていても最後まで再生する
	bool IsReaction() const override { return true; }

protected:
	// ノックバック終了後に遷移するステート名
	virtual const char* NextState() const;

private:
	// のけぞりの傾き（度）。吹き飛び・打ち上げは KnockbackData::torque の回転を使う
	static constexpr float kStunTiltDegree = 15.0f;
	static constexpr float kBlowTiltDegree = 20.0f;
	static constexpr float kTiltFollowRate = 5.0f;

	static float TiltFor(ReactionType type);

	float currentTilt_ = 0.0f;
	float targetTilt_ = 0.0f;
};
