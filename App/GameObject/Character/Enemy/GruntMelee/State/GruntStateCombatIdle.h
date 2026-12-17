#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemySensorComponent;

/// <summary>
/// 戦闘中の行動決定ステート
/// </summary>
class GruntStateCombatIdle : public EnemyStateBase {
public:
	explicit GruntStateCombatIdle(EnemySensorComponent* sensor);

	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

private:
	EnemySensorComponent* sensor_;

	bool inCooldown_ = false;
	float cooldownTimer_ = 0.0f;
};
