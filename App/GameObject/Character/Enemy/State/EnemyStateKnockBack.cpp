#include "EnemyStateKnockBack.h"
#include "GameObject/Character/Enemy/Enemy.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"

void EnemyStateKnockBack::Enter(Enemy& enemy) {
	const KnockbackComponent& knockback = enemy.GetKnockback();

	currentTilt_ = 0.0f;
	targetTilt_ = TiltFor(knockback.GetType());
}

float EnemyStateKnockBack::TiltFor(ReactionType type) {
	return (type == ReactionType::HitStun) ? kStunTiltDegree : kBlowTiltDegree;
}

void EnemyStateKnockBack::Update(Enemy& enemy, float deltaTime) {
	const KnockbackComponent& knockback = enemy.GetKnockback();

	// 見た目(レンダラーの回転を直接書かずに Enemy 経由で渡すこと)
	if (knockback.GetType() != ReactionType::HitStun) {
		// 吹き飛び・打ち上げはくるくる回す。経過時間に比例させるので回り続ける
		const float rotate = knockback.GetTorque() * knockback.GetElapsed();
		enemy.SetModelReactionRotation(EulerDegree({rotate, rotate, rotate}));
	} else {
		// 追撃でリアクションの種類が変わってもステートは入れ直さないので、傾き先は毎フレーム引き直す
		targetTilt_ = TiltFor(knockback.GetType());
		currentTilt_ = Lerp(currentTilt_, targetTilt_, deltaTime * kTiltFollowRate);
		enemy.SetModelReactionRotation(EulerDegree({currentTilt_, 0.0f, 0.0f}));
	}

	// 復帰の判定
	if (knockback.GetType() == ReactionType::HitStun) {
		// のけぞりは時間が来たらすぐ戻す
		if (!knockback.IsStunned() && knockback.IsHorizontalFinished()) {
			enemy.ChangeState(NextState());
		}
		return;
	}

	// 吹き飛び・打ち上げは着地して勢いが収まるまで
	if (!knockback.IsActive()) {
		enemy.ChangeState(NextState());
	}
}

const char* EnemyStateKnockBack::NextState() const {
	return EnemyStateName::Idle;
}

void EnemyStateKnockBack::Exit(Enemy& enemy) {
	// 傾きをここで必ず戻す
	enemy.ClearModelReactionRotation();
}
