#include "BossStateSlash.h"
#include "GameObject/Character/Enemy/Enemy.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"
#include "GameObject/Character/Enemy/Component/EnemyBoneAttackComponent.h"
#include "Audio/GameSoundLibrary.h"
#include "GameObject/Character/Enemy/BossKnight/BossKnight.h"

namespace {
	// 噛みつき。頭に小さめの判定を出す速い攻撃
	// リーチが短いぶんダメージも軽く、連発できる位置取りへの牽制に使う
	BoneAttackParams MakeBiteParams() {
		BoneAttackParams p;
		p.jointName = "Head";
		// スケール1のときのワールド単位
		p.halfExtents = {1.1f, 1.2f, 1.1f};
		p.offset = {0.0f, 0.0f, 0.0f}; // ジョイントの向きは骨ごとに違うので原点のまま使う
		p.duration = 0.88f; // Dragon_Attack のクリップ長
		p.rushSpeed = 3.0f; // 噛みつきながら少し踏み込む（振り始めの正面へ）

		p.damage.damage = 15.0f; // 噛みつき。HP100で7発
		p.damage.knockback.type = ReactionType::Knockback;
		p.damage.knockback.power = 12.0f;
		p.damage.knockback.verticalPower = 12.0f * 0.25f;
		p.damage.knockback.stunTime = 0.5f;

		// .anim.json にイベントが無い場合のフォールバック
		p.hitStartRatio = 0.55f;
		p.hitEndRatio = 0.78f;

		// 溜めを伸ばす
		p.extraWindupTime = 0.55f;

		// 溜めの間の向き直り[度/秒]
		p.windupTurnSpeed = 90.0f;

		// 予兆
		p.telegraph.shape = TelegraphShape::Fan;
		p.telegraph.radius = 2.6f;
		p.telegraph.halfAngleDeg = 50.0f;

		// 顎を鳴らす音。溜めは短いので鳴らさず、噛みついた瞬間だけ出す
		p.strikeSound = GameSound::kDragonBite;
		p.soundVolume = 0.95f;
		return p;
	}
}

AttackTelegraphParams BossStateSlash::GetTelegraph() { return MakeBiteParams().telegraph; }

BossStateSlash::BossStateSlash(EnemyBoneAttackComponent* attack) : attack_(attack) {}

void BossStateSlash::Enter(Enemy& enemy) {
	attack_->BeginAttack(enemy, MakeBiteParams());
}

void BossStateSlash::Update(Enemy& enemy, float deltaTime) {
	attack_->Update(enemy, deltaTime);
	if (attack_->IsFinished()) {
		enemy.ChangeState(BossStateName::CombatIdle);
	}
}

void BossStateSlash::Exit(Enemy& enemy) { attack_->Cancel(enemy); }
