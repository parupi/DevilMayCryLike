#include "EnemyMeleeAttackComponent.h"
#include "GameObject/Character/Enemy/Enemy.h"
#include "World3D/Object/Object3d.h"
#include "Audio/SoundManager.h"
#include <algorithm>

EnemyMeleeAttackComponent::EnemyMeleeAttackComponent(Object3d* weapon) : weapon_(weapon) {}

void EnemyMeleeAttackComponent::BeginAttack(Enemy& enemy, const MeleeAttackParams& params) {
	params_ = params;
	// 予兆は「スケール1のときのワールド単位」で書かれているので、配置スケールを掛けて実寸に合わせる
	const Vector3 ownerScale = enemy.GetWorldTransform()->GetWorldScale();
	params_.telegraph.ApplyScale(ownerScale.x, ownerScale.z);
	aim_.Begin(enemy, params_.telegraph, params_.rushSpeed > 0.0f);

	timer_ = 0.0f;
	finished_ = false;
	swingSoundPlayed_ = false;
	enemy.SetIsAttack(true);

	// 構えの音。3D で鳴らすので、遠くの敵は小さく・横の敵は横から聞こえる
	if (params_.windupSound) {
		SoundManager::GetInstance().PlaySE3D(params_.windupSound, enemy.GetWorldTransform()->GetTranslation(), params_.soundVolume);
	}
	// 体のクリップを武器の振りに合わせる
	enemy.BeginAttackAnimation(params_.windupDuration + params_.attackDuration * 0.5f);
}

void EnemyMeleeAttackComponent::ApplyWeaponPose(float t) {
	if (!params_.weaponTranslate.empty()) {
		weapon_->GetWorldTransform()->GetTranslation() = CatmullRomSpline(params_.weaponTranslate, t);
	}
	if (!params_.weaponRotate.empty()) {
		weapon_->GetRenderer(weapon_->name_)->GetWorldTransform()->GetRotation() = EulerDegree(CatmullRomSpline(params_.weaponRotate, t));
	}
}

void EnemyMeleeAttackComponent::Update(Enemy& enemy, float deltaTime) {
	if (finished_) return;

	timer_ += deltaTime;

	if (timer_ < params_.windupDuration) {
		// Windup フェーズ
		// t=0 のポーズ（構え）を維持する。敵は XZ 方向に動かない
		ApplyWeaponPose(0.0f);

		Vector3 vel = enemy.GetVelocity();
		vel.x = 0.0f;
		vel.z = 0.0f;
		enemy.SetVelocity(vel);

		// 予兆を足元へ出し直す。構えの間はまだプレイヤーへ向き直るので、予兆も一緒に回る
		const float progress = (params_.windupDuration > 0.01f) ? std::clamp(timer_ / params_.windupDuration, 0.0f, 1.0f) : 1.0f;
		aim_.Aim(enemy, progress);
	} else {
		// Attack フェーズ
		aim_.Lock(enemy);

		// 振り始めの音。Attack フェーズは毎フレーム通るので1回だけに絞る
		if (!swingSoundPlayed_) {
			swingSoundPlayed_ = true;
			if (params_.swingSound) {
				SoundManager::GetInstance().PlaySE3D(params_.swingSound, enemy.GetWorldTransform()->GetTranslation(), params_.soundVolume);
			}
		}

		float t = (timer_ - params_.windupDuration) / params_.attackDuration;
		t = std::min(t, 1.0f);

		ApplyWeaponPose(t);

		if (params_.rushSpeed > 0.0f) {
			aim_.Rush(enemy, params_.rushSpeed, params_.attackDuration, deltaTime);
		}
	}

	if (timer_ >= params_.windupDuration + params_.attackDuration) {
		finished_ = true;
		enemy.SetIsAttack(false);
		enemy.EndAttackAnimation();
		aim_.Finish(enemy);
	}
}

void EnemyMeleeAttackComponent::Cancel(Enemy& enemy) {
	// 予備動作の途中なら予兆を消し、振り始めた後なら体の向きの固定を解く
	aim_.Finish(enemy);

	// 攻撃そのものも終わった扱いにする(しないと攻撃状態が続いてしまう)
	if (finished_) return;
	finished_ = true;
	enemy.SetIsAttack(false);
	enemy.EndAttackAnimation();
}
