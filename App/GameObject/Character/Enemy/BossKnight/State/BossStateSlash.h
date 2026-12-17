#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemyBoneAttackComponent;
struct AttackTelegraphParams;

/// <summary>
/// 速い噛みつき攻撃
/// </summary>
class BossStateSlash : public EnemyStateBase {
public:
	/// <summary>
	/// この攻撃の予兆(大きさを変えると選ぶ距離も変わる)
	/// </summary>
	static AttackTelegraphParams GetTelegraph();

	explicit BossStateSlash(EnemyBoneAttackComponent* attack);
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

private:
	EnemyBoneAttackComponent* attack_;
};
