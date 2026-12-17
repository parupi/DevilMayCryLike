#include "BossStateRush.h"
#include "GameObject/Character/Enemy/Enemy.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"
#include "GameObject/Character/Enemy/Component/EnemyBoneAttackComponent.h"
#include "Audio/GameSoundLibrary.h"
#include "Audio/SoundManager.h"

namespace {
	// 突進
	BoneAttackParams MakeRushParams() {
		BoneAttackParams p;
		p.jointName = "BodyRoot";
		// スケール1のときのワールド単位
		p.halfExtents = {1.7f, 1.4f, 1.7f};
		p.offset = {0.0f, 0.0f, 0.0f}; // ジョイントの向きは骨ごとに違うので原点のまま使う
		p.duration = 0.88f; // Dragon_Attack のクリップ長
		p.rushSpeed = 22.0f; // 判定が出ている間だけ、振り始めの正面へ突っ込む

		p.damage.damage = 18.0f; // HP100で6発
		p.damage.knockback.type = ReactionType::Knockback;
		p.damage.knockback.power = 18.0f;
		p.damage.knockback.verticalPower = 18.0f * 0.35f;
		p.damage.knockback.stunTime = 0.7f;

		// 判定が出ている間だけ前進するので、窓を長めに取る
		p.preferEvents = false;
		p.hitStartRatio = 0.35f;
		p.hitEndRatio = 0.85f;

		// 溜めを伸ばす
		p.extraWindupTime = 0.6f;

		// 溜めの間の向き直り[度/秒]
		p.windupTurnSpeed = 45.0f;

		// 予兆
		p.telegraph.shape = TelegraphShape::Rect;
		p.telegraph.halfWidth = 1.9f;
		p.telegraph.length = 8.2f;
		p.telegraph.forwardOffset = -1.7f;

		// 踏み込みの音
		p.windupSound = GameSound::kDragonRushStep;
		p.soundVolume = 0.95f;
		return p;
	}
}

BossStateRush::BossStateRush(EnemyBoneAttackComponent* attack) : attack_(attack) {}

void BossStateRush::Enter(Enemy& enemy) {
	attack_->BeginAttack(enemy, MakeRushParams());
}

void BossStateRush::Update(Enemy& enemy, float deltaTime) {
	const bool wasRushing = attack_->IsHitActive();

	attack_->Update(enemy, deltaTime);

	// 走っている間だけ風を切る音を鳴らし続ける
	const bool isRushing = attack_->IsHitActive();
	if (isRushing && rushVoice_ < 0) {
		SEPlayParams loop;
		loop.name = GameSound::kDragonRushLoop;
		loop.volume = 0.8f;
		loop.loop = true;
		rushVoice_ = SoundManager::GetInstance().PlaySE(loop);
	} else if (!isRushing && wasRushing) {
		// 止まった瞬間。ループを切って、踏ん張った衝撃を出す
		StopRushLoop();
		SoundManager::GetInstance().PlaySE3D(GameSound::kDragonRushStop, enemy.GetWorldTransform()->GetTranslation(), 0.95f);
	}

	if (attack_->IsFinished()) {
		enemy.ChangeState(BossStateName::CombatIdle);
	}
}

void BossStateRush::Exit(Enemy& enemy) {
	// 被弾やブレイクで突進が中断されてもループを残さない
	StopRushLoop();
	attack_->Cancel(enemy);
}

void BossStateRush::StopRushLoop() {
	if (rushVoice_ < 0) { return; }
	SoundManager::GetInstance().StopSE(rushVoice_);
	rushVoice_ = -1;
}
