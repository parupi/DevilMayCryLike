#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemyMeleeAttackComponent;

/// <summary>
/// 通常攻撃ステート
/// </summary>
class GruntStateAttackNormal : public EnemyStateBase {
public:
	explicit GruntStateAttackNormal(EnemyMeleeAttackComponent* attack);

	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

private:
	EnemyMeleeAttackComponent* attack_;
};
