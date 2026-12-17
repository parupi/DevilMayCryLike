#pragma once
#include "GameObject/Character/Enemy/BaseState/EnemyStateBase.h"

class EnemyBoneAttackComponent;

/// <summary>
/// 高速突進攻撃
/// </summary>
class BossStateRush : public EnemyStateBase {
public:
	explicit BossStateRush(EnemyBoneAttackComponent* attack);
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy, float deltaTime) override;
	void Exit(Enemy& enemy) override;

private:
	// 突進中のループ音を止める。鳴っていなければ何もしない
	void StopRushLoop();

	EnemyBoneAttackComponent* attack_;
	// 突進中に鳴らしているループの再生番号。-1 なら鳴っていない
	int rushVoice_ = -1;
};
