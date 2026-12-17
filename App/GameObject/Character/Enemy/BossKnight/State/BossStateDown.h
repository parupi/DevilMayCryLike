#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemyMovementComponent;

/// <summary>
/// ダメージが溜まって崩れている状態
/// </summary>
class BossStateDown : public EnemyStateBase {
public:
	/// 崩れている長さ[s]
	static constexpr float kDuration = 3.0f;

	explicit BossStateDown(EnemyMovementComponent* movement);
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;
	bool IsReaction() const override { return true; }

private:
	EnemyMovementComponent* movement_;
	float timer_ = 0.0f;
};
