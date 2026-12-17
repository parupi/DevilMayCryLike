#pragma once
#include "GameObject/Character/Enemy/Enemy.h"
#include "Audio/FootstepTracker.h"
#include "Audio/GameSoundLibrary.h"
#include "GruntMeleeWeapon.h"
#include "GameObject/Character/Enemy/Component/EnemySensorComponent.h"
#include "GameObject/Character/Enemy/Component/EnemyMovementComponent.h"
#include "GameObject/Character/Enemy/Component/EnemyMeleeAttackComponent.h"
#include "Graphics/Rendering/Particle/ParticleEmitter.h"

/// <summary>
/// 近接攻撃型の敵
/// </summary>
class GruntMelee : public Enemy {
public:
	/// 見た目のモデル
	static constexpr const char* kModelName = "Enemys/Skeleton";
	/// 素の高さ約5m を約1.2m にするスケール。大きさを変えるならここ
	static constexpr float kModelScale = 0.24f;

	// Skeleton.gltf が持つクリップ
	static constexpr const char* kClipIdle = "Skeleton_Idle";
	static constexpr const char* kClipRun = "Skeleton_Running";
	static constexpr const char* kClipAttack = "Skeleton_Attack";
	static constexpr const char* kClipDeath = "Skeleton_Death";
	static constexpr const char* kClipSpawn = "Skeleton_Spawn";
	/// 振り切る瞬間の位置
	static constexpr float kAttackImpactRatio = 0.61f;

	GruntMelee(std::string objectName);
	void Initialize() override;
	void Update(float deltaTime) override;

#ifdef _DEBUG
#endif

	void OnCollisionEnter(BaseCollider* other) override;
	void OnCollisionStay(BaseCollider* other) override;
	void OnCollisionExit(BaseCollider* other) override;
	bool ReceivePlayerHit() override;

	/// <summary>骸骨なので、斬ると白い骨の欠片が飛ぶ</summary>
	HitMaterial GetHitMaterial() const override { return HitMaterial::Bone; }

	const char* GetSpawnSound() const override { return GameSound::kSkeletonSpawn; }
	const char* GetDeathSound() const override { return GameSound::kSkeletonDeath; }

protected:
	/// <summary>死亡演出終了時に武器を後始末する</summary>
	void OnDeathEffectFinished() override;
	/// <summary>死亡待ちに入ったら構えの途中の攻撃を畳む（予兆も閃光なしで消える）</summary>
	void OnPendingDeathEntered() override;

private:
	GruntMeleeWeapon* weapon_ = nullptr;
	ParticleEmitter* chargeEmitter_ = nullptr;

	float chargeEmitTimer_ = 0.0f;
	static constexpr float kChargeEmitInterval = 0.1f;

	std::unique_ptr<EnemySensorComponent> sensor_;
	std::unique_ptr<EnemyMovementComponent> movement_;
	std::unique_ptr<EnemyMeleeAttackComponent> meleeAttack_;

	// 足音の刻み。骸骨は軽いので歩幅を短めに取る
	FootstepTracker footstep_;
};
