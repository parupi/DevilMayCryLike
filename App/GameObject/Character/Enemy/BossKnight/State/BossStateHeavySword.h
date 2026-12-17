#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemyBoneAttackComponent;
struct AttackTelegraphParams;

/// <summary>
/// 遅くて強力な叩きつけ攻撃
/// </summary>
class BossStateHeavySword : public EnemyStateBase {
public:
	/// <summary>
	/// この攻撃の予兆(大きさを変えると選ぶ距離も変わる)
	/// </summary>
	static AttackTelegraphParams GetTelegraph();

	explicit BossStateHeavySword(EnemyBoneAttackComponent* attack);
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

private:
	EnemyBoneAttackComponent* attack_;
};
