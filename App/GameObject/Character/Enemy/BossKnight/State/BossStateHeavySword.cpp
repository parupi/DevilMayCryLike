#include "BossStateHeavySword.h"
#include "GameObject/Character/Enemy/Enemy.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"
#include "GameObject/Character/Enemy/Component/EnemyBoneAttackComponent.h"
#include "Audio/GameSoundLibrary.h"

namespace {
	// 叩きつけ
	BoneAttackParams MakeSlamParams() {
		BoneAttackParams p;
		p.jointName = "BodyRoot"; // 体ごと叩きつけるので体幹に付ける
		// スケール1のときのワールド単位
		p.halfExtents = {1.7f, 1.5f, 1.7f};
		p.offset = {0.0f, 0.0f, 0.0f}; // ジョイントの向きは骨ごとに違うので原点のまま使う
		p.duration = 1.67f; // Dragon_Attack2 のクリップ長
		p.rushSpeed = 0.0f; // その場で叩きつける

		p.damage.damage = 25.0f; // 噛みつきより重い。HP100で4発
		p.damage.knockback.type = ReactionType::Knockback;
		p.damage.knockback.power = 22.0f;
		p.damage.knockback.verticalPower = 22.0f * 0.5f;
		p.damage.knockback.stunTime = 0.9f;

		// Dragon_Attack2 の叩きつけの窓(Dragon.anim.json の hit_start と揃えてある)
		p.hitStartRatio = 0.19f; // 0.317秒
		p.hitEndRatio = 0.31f; // 0.52秒

		// 溜めを伸ばす
		p.extraWindupTime = 1.5f;

		// 予兆
		p.telegraph.shape = TelegraphShape::Circle;
		p.telegraph.radius = 2.4f;

		// 振り上げている間の地鳴りと、叩きつけた瞬間の衝撃
		p.windupSound = GameSound::kDragonSlamCharge;
		p.strikeSound = GameSound::kDragonSlamImpact;
		p.soundVolume = 1.0f;
		return p;
	}
}

AttackTelegraphParams BossStateHeavySword::GetTelegraph() { return MakeSlamParams().telegraph; }

BossStateHeavySword::BossStateHeavySword(EnemyBoneAttackComponent* attack) : attack_(attack) {}

void BossStateHeavySword::Enter(Enemy& enemy) {
	attack_->BeginAttack(enemy, MakeSlamParams());
}

void BossStateHeavySword::Update(Enemy& enemy, float deltaTime) {
	attack_->Update(enemy, deltaTime);
	if (attack_->IsFinished()) {
		enemy.ChangeState(BossStateName::CombatIdle);
	}
}

void BossStateHeavySword::Exit(Enemy& enemy) { attack_->Cancel(enemy); }
