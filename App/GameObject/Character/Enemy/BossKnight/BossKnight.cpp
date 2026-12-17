#include "BossKnight.h"
#include <algorithm>
#include <cmath>
#include "GameObject/Character/Player/Player.h"
#include <World3D/Object/Renderer/RendererManager.h>
#include <World3D/Object/Renderer/ModelRenderer.h>
#include <World3D/Object/Model/ModelManager.h>
#include <World3D/Collider/AABBCollider.h>
#include <World3D/Collider/OBBCollider.h>
#include <World3D/Collider/CollisionManager.h>
#include "GameObject/Character/Combat/CombatHitResolver.h"
#include "GameObject/Character/Enemy/EnemyStateNames.h"
#include "GameObject/Character/Enemy/State/EnemyStateAir.h"
#include "Graphics/Rendering/Particle/ParticleManager.h"
#include "Utility/Logger.h"
#include "Audio/SoundManager.h"
#ifdef _DEBUG
#endif

#include "State/BossStateCombatIdle.h"
#include "State/BossStateApproach.h"
#include "State/BossStateSlash.h"
#include "State/BossStateHeavySword.h"
#include "State/BossStateRush.h"
#include "State/BossStateBreath.h"
#include "State/BossStateDown.h"
#include "State/BossStateRoar.h"
#include "GameObject/Camera/GameCamera.h"
#include "World3D/Camera/CameraManager.h"

BossKnight::BossKnight(std::string objectName) : Enemy(objectName) {
	// ModelRenderer は FindModel するだけで読み込みはしないので、ここで読んでおく
	ModelManager::GetInstance().LoadSkinnedModel(kModelName);
	ModelManager::GetInstance().LoadModel("Sword");
	RendererManager::GetInstance().AddRenderer(std::make_unique<ModelRenderer>(name_, kModelName));
	AddRenderer(RendererManager::GetInstance().FindRender(name_));
	GetRenderer(name_)->GetWorldTransform()->GetScale() = {kModelScale, kModelScale, kModelScale};
	SetModelRotationOffset(EulerDegree({0.0f, 180.0f, 0.0f}));
	// Dragon_Death は倒れきっても体が浮いたまま終わるので、倒れるのに合わせて沈める
	SetDeathModelSink(kDeathModelSink);
	// 大きな体なので、プレイヤーへ一瞬では振り向かない（攻撃の溜めの間はさらに遅くなる）
	SetFaceTurnSpeed(kFaceTurnSpeed);

	hp_ = kMaxHp;
	maxHp_ = kMaxHp;

	SetKnockbackResistance(KnockbackResistance{kKnockbackResistance, false, false, false,});
}

void BossKnight::Initialize() {

	// 攻撃判定の生成
	CollisionManager::GetInstance().AddCollider(std::make_unique<OBBCollider>(name_ + "Hitbox"));
	CollisionManager::GetInstance().FindCollider(name_ + "Hitbox")->category_ = CollisionCategory::EnemyWeapon;

	auto hitbox = std::make_unique<EnemyHitbox>(name_ + "Hitbox");
	hitbox->AddCollider(CollisionManager::GetInstance().FindCollider(name_ + "Hitbox"));
	hitbox->Initialize();
	hitbox->SetupAttachment(GetRenderer(name_));
	hitbox_ = hitbox.get();
	Object3dManager::GetInstance().AddObject(std::move(hitbox));

	// コンポーネント生成
	sensor_ = std::make_unique<EnemySensorComponent>();
	sensor_->SetDetectionRange(25.0f); // 広い感知範囲
	movement_ = std::make_unique<EnemyMovementComponent>();
	boneAttack_ = std::make_unique<EnemyBoneAttackComponent>(hitbox_);
	breathEffect_ = std::make_unique<BossBreathEffect>();
	breathEffect_->Initialize(name_);
	attackEffect_ = std::make_unique<BossAttackEffect>();
	attackEffect_->Initialize(name_);

	// ステート登録(ボスはのけぞらないので KnockBack ステートは持たない)
	states_[EnemyStateName::Air] = std::make_unique<EnemyStateAir>();

	// CombatIdle は3インスタンスに分かれるので、記憶は battleMemory_ で共有する
	states_[EnemyStateName::Idle] = std::make_unique<BossStateCombatIdle>(sensor_.get(), movement_.get(), kMaxHp, &battleMemory_);
	states_[EnemyStateName::Move] = std::make_unique<BossStateCombatIdle>(sensor_.get(), movement_.get(), kMaxHp, &battleMemory_);

	states_[BossStateName::CombatIdle] = std::make_unique<BossStateCombatIdle>(sensor_.get(), movement_.get(), kMaxHp, &battleMemory_);
	states_[BossStateName::Approach] = std::make_unique<BossStateApproach>(movement_.get());
	states_[BossStateName::Slash] = std::make_unique<BossStateSlash>(boneAttack_.get());
	states_[BossStateName::HeavySword] = std::make_unique<BossStateHeavySword>(boneAttack_.get());
	states_[BossStateName::Rush] = std::make_unique<BossStateRush>(boneAttack_.get());
	states_[BossStateName::Breath] = std::make_unique<BossStateBreath>(boneAttack_.get(), breathEffect_.get());
	states_[BossStateName::Down] = std::make_unique<BossStateDown>(movement_.get());
	states_[BossStateName::Roar] = std::make_unique<BossStateRoar>(movement_.get());

	// アニメーションの割り当て
	RegisterStateClip(EnemyStateName::Idle, kClipIdle);
	RegisterStateClip(EnemyStateName::Move, kClipIdle);
	RegisterStateClip(EnemyStateName::Air, kClipIdle);
	RegisterStateClip(BossStateName::CombatIdle, kClipIdle);
	RegisterStateClip(BossStateName::Approach, kClipIdle);
	RegisterStateClip(BossStateName::Slash, kClipAttack, false, kAttackImpactRatio);
	RegisterStateClip(BossStateName::HeavySword, kClipAttack2, false, kAttack2ImpactRatio);
	RegisterStateClip(BossStateName::Rush, kClipAttack, false, kAttackImpactRatio);
	// ブレスは叩きつけと同じクリップを引き伸ばして使う
	RegisterStateClip(BossStateName::Breath, kClipAttack2, false, kAttack2ImpactRatio);
	// 崩れは被弾クリップを崩れの長さへ引き伸ばして1回流す（速さは BossStateDown が決める）
	RegisterStateClip(BossStateName::Down, kClipHit, false);
	// 咆哮は羽ばたきを速く回して見せる
	RegisterStateClip(BossStateName::Roar, kClipIdle);
	// 出現専用のクリップは無いので、ディゾルブ中は Flying をループさせておく
	SetSpawnClip(kClipIdle, true);
	SetDeathClip(kClipDeath);


	// パーティクル: チャージエフェクト（予備動作中に収束するリング）
	ParticleManager::GetInstance().CreateEmitter(name_ + "ChargeEffect");
	chargeEmitter_ = ParticleManager::GetInstance().GetEmitters().at(name_ + "ChargeEffect").get();
	chargeEmitter_->SetParent(GetWorldTransform());
	chargeEmitter_->AddParticle("EnemyChargeRing");

	// スーパーアーマー中に体から立ち上る紫のオーラ
	ParticleManager::GetInstance().CreateEmitter(name_ + "ArmorAura");
	auraEmitter_ = ParticleManager::GetInstance().GetEmitters().at(name_ + "ArmorAura").get();
	auraEmitter_->SetParent(GetRenderer(name_)->GetWorldTransform());
	auraEmitter_->SetShapeModel(kModelName); // 本体と同じモデルの表面からエミット
	auraEmitter_->AddParticle("BossArmorAura");
	auraEmitter_->GetParticles()[0].count = 50; // 1回のEmitで出す数

	// パーティクル: スーパーアーマー中の被弾で弾かれたことを示す紫の火花
	ParticleManager::GetInstance().CreateEmitter(name_ + "ArmorHitSpark");
	armorHitEmitter_ = ParticleManager::GetInstance().GetEmitters().at(name_ + "ArmorHitSpark").get();
	armorHitEmitter_->SetParent(GetWorldTransform());
	armorHitEmitter_->AddParticle("BossArmorHitSpark");
	armorHitEmitter_->GetParticles()[0].count = 16; // 1ヒットで16粒の火花を散らす

	// 必殺技ブレスの VFX
	BossBreathEffect::LoadVfx();
	// VFX: 噛みつき・叩きつけ・突進・咆哮（土煙・衝撃・地面のひび・唾液）
	BossAttackEffect::LoadVfx();
	// VFX: フェーズ移行の咆哮の衝撃波 ──（ブレスと同じく未登録のときだけ読む）
	if (!ParticleManager::GetInstance().GetEmitters().contains(kRoarVfxName)) {
		if (!ParticleManager::GetInstance().LoadVFX(kRoarVfxName)) {
			Logger::Log("BossKnight: Resource/VFX/BossRoar.vfx.json を読み込めませんでした（咆哮の衝撃波が出ません）\n");
		}
	}

	Enemy::Initialize();

	// 出現・死亡演出のディゾルブ対象に武器も含める
	if (appearanceFx_) {
		appearanceFx_->AddRenderer(RendererManager::GetInstance().FindRender(name_ + "Weapon"));
	}

	// 初期ステートを CombatIdle に設定（Enemy::Initialize は "Air" にセットする）
	ChangeState(BossStateName::CombatIdle);
}

void BossKnight::Update(float deltaTime) {
	// 死亡演出終了後は武器が後始末済みのため、本体の後始末だけ行う
	if (!IsAlive()) {
		Enemy::Update(deltaTime);
		// ブレスの途中で倒されても、ライトや画面の効果を焼き付けたままにしない（要求が途絶えて余韻へ移る）
		if (breathEffect_) breathEffect_->Update(*this, deltaTime);
		if (attackEffect_) attackEffect_->Update(*this, deltaTime, BossActionKind::None, *boneAttack_);
		return;
	}

	// 未出現時は判定を切り、非アクティブ時の共通処理（消灯など）だけ行う
	if (!isActive_) {
		if (hitbox_) hitbox_->Deactivate();
		Enemy::Update(deltaTime);
		if (breathEffect_) breathEffect_->Update(*this, deltaTime);
		if (attackEffect_) attackEffect_->Update(*this, deltaTime, BossActionKind::None, *boneAttack_);
		return;
	}

	// ボスは被弾で吹き飛ばないので、velocity_.y を横取りするステートが無い
	// 重力は常にここで掛けてよい
	SetAcceleration({0.0f, GetOnGround() ? 0.0f : -9.8f, 0.0f});

	// 出現・死亡演出中と死亡待ちの間は攻撃ごと中断する
	if (IsAppearanceEffectPlaying() || IsPendingDeath()) {
		boneAttack_->Cancel(*this);
		if (hitbox_) hitbox_->Deactivate();
	} else {
		// ブレイク値の減衰と崩れ。演出中は溜めも崩れもしない
		UpdateBreak(deltaTime);
	}

	// 予備動作中にチャージリングを発射
	// 溜めが進むほど間隔を詰めて、いつ振ってくるかが見た目から読めるようにする
	if (boneAttack_->IsWindingUp()) {
		const float t = boneAttack_->GetWindupProgress();
		const float interval = kChargeEmitIntervalStart + (kChargeEmitIntervalEnd - kChargeEmitIntervalStart) * t;
		chargeEmitTimer_ += deltaTime;
		if (chargeEmitTimer_ >= interval) {
			chargeEmitter_->Emit();
			chargeEmitTimer_ = 0.0f;
		}
	} else {
		chargeEmitTimer_ = 0.0f;
	}

	// 体の発光と追従ライト（弾かれの紫・攻撃の溜めの橙）をまとめて更新
	UpdateBodyVisual(deltaTime);

	Enemy::Update(deltaTime);

	// ブレスの演出。口のジョイントの位置を使うので、ポーズ更新（Enemy::Update）の後に回す
	if (breathEffect_) {
		breathEffect_->Update(*this, deltaTime);
	}
	// 噛みつき・叩きつけ・突進・咆哮の演出と、移動・着地の砂埃。出現・死亡演出中は攻撃の演出を出さない
	if (attackEffect_) {
		const BossActionKind action = IsAppearanceEffectPlaying() ? BossActionKind::None : GetCurrentAction();
		attackEffect_->Update(*this, deltaTime, action, *boneAttack_);
	}

	// ヒットボックスをジョイントへ合わせ直す(ポーズ更新より後に呼ぶこと)
	if (hitbox_) {
		hitbox_->Apply();
	}
}


bool BossKnight::IsInState(const char* stateName) const {
	auto it = states_.find(stateName);
	return it != states_.end() && currentState_ == it->second.get();
}

BossActionKind BossKnight::GetCurrentAction() const {
	if (IsInState(BossStateName::Slash)) return BossActionKind::Bite;
	if (IsInState(BossStateName::HeavySword)) return BossActionKind::Slam;
	if (IsInState(BossStateName::Rush)) return BossActionKind::Rush;
	if (IsInState(BossStateName::Breath)) return BossActionKind::Breath;
	if (IsInState(BossStateName::Roar)) return BossActionKind::Roar;
	return BossActionKind::None;
}

void BossKnight::DrawEffect() {
	if (attackEffect_) attackEffect_->Draw();
}

bool BossKnight::IsKnockbackImmune() const {
	// 弾いた演出を出すか
	if (IsInState(BossStateName::Roar)) return true;
	return IsInState(BossStateName::Rush) && boneAttack_ && boneAttack_->IsHitActive();
}

const KnockbackResistance& BossKnight::GetKnockbackResistance() const {
	// 突進ステートの間と咆哮中は完全無効
	static const KnockbackResistance kImmune{1.0f, false, false, false};
	if (IsInState(BossStateName::Rush) || IsInState(BossStateName::Roar)) return kImmune;
	return Enemy::GetKnockbackResistance();
}

void BossKnight::UpdateBodyVisual(float deltaTime) {
	// アーマー中被弾フラッシュのタイマーを進める（アーマー解除後も残光が消えるまで減衰させる）
	if (armorHitFlashTimer_ > 0.0f) {
		armorHitFlashTimer_ -= deltaTime;
		if (armorHitFlashTimer_ < 0.0f) armorHitFlashTimer_ = 0.0f;
	}

	const bool effectPlaying = IsAppearanceEffectPlaying();
	const bool armorActive = IsKnockbackImmune() && !effectPlaying;

	// 攻撃の溜め具合。振り抜いた瞬間に発光がパチッと消えないよう追従させる
	const float windupTarget = (boneAttack_->IsWindingUp() && !IsAppearanceEffectPlaying()) ? boneAttack_->GetWindupProgress() : 0.0f;
	float follow = kWindupGlowFollowRate * deltaTime;
	if (follow > 1.0f) follow = 1.0f;
	windupGlow_ += (windupTarget - windupGlow_) * follow;

	if (!effectPlaying && IsInState(BossStateName::Roar)) {
		// 咆哮
		auraEmitTimer_ = 0.0f;
		armorTintPhase_ = 0.0f;

		const float elapsed = static_cast<const BossStateRoar*>(currentState_)->GetElapsed();
		float glow = elapsed / BossStateRoar::kBurstTime;
		if (elapsed >= BossStateRoar::kBurstTime) {
			const float fade = (elapsed - BossStateRoar::kBurstTime) / (BossStateRoar::kDuration - BossStateRoar::kBurstTime);
			glow = 1.0f - fade;
		}
		glow = std::clamp(glow, 0.0f, 1.0f);

		if (characterLight_) {
			characterLight_->SetColorOverride({1.0f, 0.2f, 0.08f, 1.0f});
			characterLight_->SetIntensityScale(1.0f + 3.0f * glow);
		}
		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint({1.0f, 0.15f, 0.05f, 0.9f * glow});
		}
	} else if (armorActive) {
		// 紫オーラ（体のメッシュ表面から発生）
		auraEmitTimer_ += deltaTime;
		while (auraEmitTimer_ >= kAuraEmitInterval) {
			auraEmitter_->Emit();
			auraEmitTimer_ -= kAuraEmitInterval;
		}

		// 追従ライトを紫+増光にして周囲へ状態を知らせる
		if (characterLight_) {
			characterLight_->SetColorOverride({0.65f, 0.3f, 1.0f, 1.0f});
			characterLight_->SetIntensityScale(2.0f);
		}

		// 体と武器を紫に発光させる（ゆっくり脈動 + 被弾時に一瞬強く光る）
		armorTintPhase_ += deltaTime;
		float pulse = 0.30f + 0.15f * std::sin(armorTintPhase_ * 10.0f);
		pulse += (armorHitFlashTimer_ / kArmorHitFlashDuration) * 0.6f; // 被弾フラッシュ
		const Vector4 tint = {0.45f, 0.15f, 0.8f, pulse};

		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint(tint);
		}
	} else if (windupGlow_ > 0.01f) {
		// 攻撃の溜め
		auraEmitTimer_ = 0.0f;
		armorTintPhase_ = 0.0f;

		// 二乗にして、溜めの終盤で一気に明るくなるカーブにする
		const float glow = windupGlow_ * windupGlow_;

		if (characterLight_) {
			characterLight_->SetColorOverride({1.0f, 0.45f, 0.12f, 1.0f});
			characterLight_->SetIntensityScale(1.0f + 2.5f * glow);
		}

		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint({1.0f, 0.3f, 0.05f, 0.8f * glow});
		}
	} else if (!effectPlaying && IsInState(BossStateName::Down)) {
		// 崩れ: 追従ライトを落とし、体を黄色くゆっくり明滅させて「今が攻め時」を見せる
		auraEmitTimer_ = 0.0f;
		armorTintPhase_ = 0.0f;
		bodyPulsePhase_ += deltaTime;
		const float pulse = 0.14f + 0.08f * std::sin(bodyPulsePhase_ * 6.0f);

		if (characterLight_) {
			characterLight_->SetColorOverride({1.0f, 0.85f, 0.35f, 1.0f});
			characterLight_->SetIntensityScale(0.6f);
		}
		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint({1.0f, 0.8f, 0.25f, pulse});
		}
	} else if (!effectPlaying && battleMemory_.shownPhase >= 3) {
		// 瀕死（フェーズ3の咆哮の後）: 体に赤い脈動を残して、追い詰めたことを見せる
		auraEmitTimer_ = 0.0f;
		armorTintPhase_ = 0.0f;
		bodyPulsePhase_ += deltaTime;
		const float pulse = 0.10f + 0.06f * std::sin(bodyPulsePhase_ * 3.0f);

		if (characterLight_) {
			characterLight_->SetColorOverride({1.0f, 0.2f, 0.1f, 1.0f});
			characterLight_->SetIntensityScale(1.4f);
		}
		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint({0.9f, 0.1f, 0.05f, pulse});
		}
	} else {
		// アーマーも溜めも無し（出現・死亡演出中も含む）: すべての表示を通常状態に戻す
		auraEmitTimer_ = 0.0f;
		armorTintPhase_ = 0.0f;

		if (characterLight_) {
			characterLight_->ClearColorOverride();
			characterLight_->SetIntensityScale(1.0f);
		}

		if (auto* bodyRenderer = GetRenderer(name_)) {
			bodyRenderer->SetEmissiveTint({0.0f, 0.0f, 0.0f, 0.0f});
		}
	}
}

void BossKnight::OnDeathEffectFinished() {
	// 攻撃判定を後始末する（本体は Enemy::Update の !isAlive_ 側で後始末される）
	if (hitbox_) {
		hitbox_->Deactivate();
		hitbox_->isAlive = false;
		hitbox_->ResetObject();
		hitbox_ = nullptr;
	}
}

void BossKnight::OnPendingDeathEntered() {
	// 待機へ戻す
	ChangeState(BossStateName::CombatIdle);
	boneAttack_->Cancel(*this);
	if (hitbox_) hitbox_->Deactivate();
}

void BossKnight::UpdateBreak(float deltaTime) {
	if (IsInState(BossStateName::Down)) return;

	if (breakGauge_ >= breakThreshold_) {
		// 突進（溜めも含む）と咆哮は途中で崩さない。終わって次の行動へ移るところで崩す
		if (IsInState(BossStateName::Rush) || IsInState(BossStateName::Roar)) return;
		StartBreak();
		return;
	}

	// しばらく殴られなければ少しずつ抜けていく（間を空けてちまちま当てても崩れない）
	if (breakDecayTimer_ > 0.0f) {
		breakDecayTimer_ -= deltaTime;
		return;
	}
	breakGauge_ -= kBreakDecayRate * deltaTime;
	if (breakGauge_ < 0.0f) breakGauge_ = 0.0f;
}

void BossKnight::StartBreak() {
	breakGauge_ = 0.0f;
	breakDecayTimer_ = 0.0f;
	breakThreshold_ += kBreakThresholdStep;
	// 攻めの流れが切れたので、連携や連続を避けるための「直前の行動」は忘れる
	battleMemory_.lastAction = BossBattleMemory::kNoAction;

	// 攻撃の途中なら、そのステートの Exit が攻撃ごと中断する（予兆も判定も消える）
	ChangeState(BossStateName::Down);

	// 崩れた瞬間をはっきり見せる: 重いヒットストップ・白フラッシュ・揺れ・火花
	hitStop_->Start(kBreakHitStopTime, kBreakHitStopIntensity, HitStopStrength::Heavy);
	FlashLight();
	PlayHitFlash();
	if (auto* camera = dynamic_cast<GameCamera*>(CameraManager::GetInstance().GetActiveCamera())) {
		camera->AddShake(kBreakShakeTrauma);
	}
	ParticleManager::GetInstance().PlayVFX(kBreakVfxName, GetWorldTransform()->GetTranslation(), kBreakVfxCountScale);
	// 崩れて倒れ込む音
	SoundManager::GetInstance().PlaySE3D(GameSound::kDragonBreak, GetWorldTransform()->GetTranslation(), 1.0f);
}

void BossKnight::OnCollisionEnter(BaseCollider* other) {
	Enemy::OnCollisionEnter(other);
}

bool BossKnight::ReceivePlayerHit() {
	if (!player_ || !player_->IsAttack()) return false;
	// 出現・死亡演出中は被弾処理をしない
	if (IsAppearanceEffectPlaying()) return false;

	// ① 攻撃判定がヒット
	const AttackData atk = player_->GetAttackData(); // 値返しなのでローカルにコピー
	const bool isArmorHit = IsKnockbackImmune();
	const bool isDown = IsInState(BossStateName::Down);

	// 攻撃がヒットしたのでライトを強く光らせる
	FlashLight();
	// 弾いた場合は紫の発光（UpdateBodyVisual）で見せるので白フラッシュは出さない
	if (!isArmorHit) {
		PlayHitFlash();
	}

	// 咆哮の間は攻撃を受け付けない。弾いた演出だけ出して、ダメージもノックバックも入れない
	if (IsInState(BossStateName::Roar)) {
		// 紫の火花で弾いた音。攻撃が通っていないことを音でも伝える
		SoundManager::GetInstance().PlaySE3D(GameSound::kDragonArmorSpark, GetWorldTransform()->GetTranslation(), 0.8f);
		hitStop_->Start(atk.hitStopTime * 0.35f, atk.hitStopIntensity, atk.hitStopStrength);
		armorHitEmitter_->Emit();
		armorHitFlashTimer_ = kArmorHitFlashDuration;
		return true;
	}

	// ② ダメージ計算(死亡待ちの間はダメージを入れない)
	const bool isPendingDeath = IsPendingDeath();
	const float damage = atk.damage * (isDown ? kDownDamageScale : 1.0f);
	if (!isPendingDeath) {
		hp_ -= damage;
		RecordDamage(damage);
	}

	// ブレイク値を溜める(崩れている間は溜めない)
	if (!isDown && !isPendingDeath) {
		breakGauge_ += atk.damage;
		breakDecayTimer_ = kBreakDecayDelay;
	}

	// ③④ 方向と耐性
	CombatHit::Attacker attacker;
	attacker.position = player_->GetWorldTransform()->GetTranslation();
	attacker.forward = player_->GetForward();
	const CombatHit::Result hit = CombatHit::Resolve(atk, attacker, GetWorldTransform()->GetTranslation(), GetKnockbackResistance());

	if (hp_ <= 0.0f) {
		if (CanDie()) {
			// 死亡待ちへ
			const Vector3 awayFromPlayer = GetWorldTransform()->GetTranslation() - player_->GetWorldTransform()->GetTranslation();
			EnterPendingDeath(awayFromPlayer, CombatHit::ApplyTypeScale(atk.knockback), false);
		} else {
			// まだ死亡できない（トレーニングの敵無敵など）ので生存を維持する
			hp_ = 1.0f;
		}
	}

	// ⑤⑥ ノックバック
	ApplyKnockback(hit.info, hit.causesReaction);

	// ⑦⑧ ヒットストップと演出
	if (isArmorHit) {
		// 弾かれた演出
		// 紫の火花で弾いた音
		SoundManager::GetInstance().PlaySE3D(GameSound::kDragonArmorSpark, GetWorldTransform()->GetTranslation(), 0.8f);
		hitStop_->Start(atk.hitStopTime * 0.35f, atk.hitStopIntensity, atk.hitStopStrength);
		armorHitEmitter_->Emit();
		armorHitFlashTimer_ = kArmorHitFlashDuration;
		return true;
	}

	// 通常時のヒットストップ（手応えはここで返す）
	hitStop_->Start(atk.hitStopTime, atk.hitStopIntensity * 3.0f, atk.hitStopStrength);

	// 鱗を斬られた鈍い手応え。剣側の材質音（HitArmor）に重ねてボスの位置から鳴らす
	SoundManager::GetInstance().PlaySE3D(GameSound::kDragonHit, GetWorldTransform()->GetTranslation(), 0.7f);
	return true;
}

void BossKnight::OnCollisionStay(BaseCollider* other) { Enemy::OnCollisionStay(other); }
void BossKnight::OnCollisionExit(BaseCollider* other) { Enemy::OnCollisionExit(other); }
