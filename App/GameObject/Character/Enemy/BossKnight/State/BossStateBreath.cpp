#include "BossStateBreath.h"
#include <algorithm>
#include "GameObject/Character/Enemy/Enemy.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"
#include "GameObject/Character/Enemy/Component/EnemyBoneAttackComponent.h"
#include "GameObject/Character/Enemy/BossKnight/BossBreathEffect.h"
#include "Audio/GameSoundLibrary.h"
#include "Audio/SoundManager.h"

namespace {
	// 火炎ブレス。口から前方へまっすぐ伸びる炎の帯
	// 判定は体の正面基準なので、頭の骨のローカル軸に振り回されない
	BoneAttackParams MakeBreathParams() {
		BoneAttackParams p;
		p.orientToBody = true; // jointName は使わない

		// スケール1のときのワールド単位
		p.halfExtents = {0.875f, 0.75f, 2.75f};
		// 体の正面基準（+Z がプレイヤー側・+Y が上）
		// 口元の高さから前方へ、足元のプレイヤーまで届く帯を張る
		p.offset = {0.0f, 0.75f, 3.0f};

		// クリップより長い分は引き伸ばして流す
		p.duration = 2.8f;
		p.rushSpeed = 0.0f; // その場で吐き続ける

		p.damage.damage = 35.0f; // 叩きつけ(25)より更に重い必殺技。HP100で3発
		p.damage.knockback.type = ReactionType::Knockback;
		p.damage.knockback.power = 20.0f;
		p.damage.knockback.verticalPower = 20.0f * 0.35f;
		p.damage.knockback.stunTime = 1.0f;

		// 炎を長く出すため比率で窓を作る
		p.preferEvents = false;
		p.hitStartRatio = 0.35f; // 0.98秒。ここまでがクリップ側の溜め
		p.hitEndRatio = 0.93f; // 判定（＝炎）は約1.6秒続く

		// 溜めは通常攻撃の3種より更に長い。合計2.4秒あるので必殺技だと分かる
		p.extraWindupTime = 1.4f;

		// 溜めの間の向き直り[度/秒]。溜めが一番長いぶん一番遅くして、
		// 帯の外へ走り込めば避けられるようにする
		p.windupTurnSpeed = 35.0f;

		// 予兆
		p.telegraph.shape = TelegraphShape::Rect;
		p.telegraph.halfWidth = 0.875f;
		p.telegraph.length = 5.5f;
		p.telegraph.forwardOffset = 0.25f;
		return p;
	}
}

AttackTelegraphParams BossStateBreath::GetTelegraph() { return MakeBreathParams().telegraph; }

BossStateBreath::BossStateBreath(EnemyBoneAttackComponent* attack, BossBreathEffect* effect) : attack_(attack), effect_(effect) {}

void BossStateBreath::Enter(Enemy& enemy) {
	attack_->BeginAttack(enemy, MakeBreathParams());
	fireTimer_ = 0.0f;
	wasFiring_ = false;
	// 溜めの間はゆっくり向き直る

	// 息を吸い込む音。溜めの長さぶん鳴るので、ここで一度だけ出す
	SoundManager::GetInstance().PlaySE3D(GameSound::kDragonBreathCharge, enemy.GetWorldTransform()->GetTranslation(), 0.9f);
}

void BossStateBreath::Update(Enemy& enemy, float deltaTime) {
	attack_->Update(enemy, deltaTime);

	// 炎の音
	const bool isFiring = attack_->IsHitActive();
	if (isFiring && !wasFiring_) {
		const Vector3 position = enemy.GetWorldTransform()->GetTranslation();
		SoundManager::GetInstance().PlaySE3D(GameSound::kDragonBreathIgnite, position, 1.0f);

		SEPlayParams flame;
		flame.name = GameSound::kDragonBreathLoop;
		flame.volume = 0.85f;
		flame.loop = true;
		breathVoice_ = SoundManager::GetInstance().PlaySE(flame);
	} else if (!isFiring && wasFiring_) {
		StopBreathLoop();
		SoundManager::GetInstance().PlaySE3D(GameSound::kDragonBreathEnd, enemy.GetWorldTransform()->GetTranslation(), 0.7f);
	}
	wasFiring_ = isFiring;

	if (effect_) {
		if (attack_->IsWindingUp()) {
			effect_->RequestCharge(attack_->GetWindupProgress());
		} else if (attack_->IsHitActive()) {
			// 炎の帯の大きさは予兆と同じ（体の位置から奥の端まで）。配置スケールを掛けて実寸にする
			static const BoneAttackParams kParams = MakeBreathParams();
			const Vector3 scale = enemy.GetWorldTransform()->GetWorldScale();
			AttackTelegraphParams band = kParams.telegraph;
			band.ApplyScale(scale.x, scale.z);

			const float fireDuration = kParams.duration * (kParams.hitEndRatio - kParams.hitStartRatio);
			fireTimer_ += deltaTime;
			effect_->RequestFire(std::clamp(fireTimer_ / fireDuration, 0.0f, 1.0f), band.forwardOffset + band.length, band.halfWidth);
		} else {
			// 吐き終わって構えを解いている間。演出は余韻へ移る
			effect_->RequestStop();
		}
	}

	if (attack_->IsFinished()) {
		enemy.ChangeState(BossStateName::CombatIdle);
	}
}

void BossStateBreath::Exit(Enemy& enemy) {
	// 途中で中断された場合も含め、予兆と体の向きの固定を後始末する
	attack_->Cancel(enemy);
	// 崩れなどで途中で抜けても、炎を出しっぱなしにしない
	if (effect_) {
		effect_->RequestStop();
	}
	// 音の方も同じ。ループなので消し忘れると炎だけ鳴り続ける
	StopBreathLoop();
}

void BossStateBreath::StopBreathLoop() {
	if (breathVoice_ < 0) { return; }
	SoundManager::GetInstance().StopSE(breathVoice_);
	breathVoice_ = -1;
}
