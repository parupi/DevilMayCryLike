#include "Player.h"
#include "State/PlayerStateIdle.h"
#include "State/PlayerStateMove.h"
#include "World3D/Object/Renderer/RendererManager.h"
#include "World3D/Object/Renderer/PrimitiveRenderer.h"
#include "World3D/Object/Model/ModelManager.h"
#include "World3D/Collider/AABBCollider.h"
#include "World3D/Collider/OBBCollider.h"
#include "World3D/Collider/CollisionManager.h"
#include "GameObject/Character/Combat/CombatHitResolver.h"
#include "Utility/DeltaTime.h"
#include "Utility/TimeManager.h"
#include "State/PlayerStateJump.h"
#include "State/PlayerStateAir.h"
#include "World3D/Primitive/PrimitiveLineDrawer.h"
#include "State/Attack/PlayerStateAttack.h"
#ifdef _DEBUG
#endif
#include "Scene/Transition/TransitionManager.h"
#include "State/PlayerStateDeath.h"
#include "State/PlayerStateClear.h"
#include "State/PlayerStateKnockBack.h"
#include "State/PlayerStateDodge.h"
#include "State/PlayerStateDash.h"
#include "State/PlayerStateJustDodge.h"
#include "Controller/PlayerInput.h"
#include "Graphics/Rendering/Sprite/SpriteManager.h"
#include "Graphics/Rendering/Particle/ParticleManager.h"
#include "World3D/Object/Model/Animation/AnimationPlayer.h"
#include "World3D/Object/Model/Animation/SkinnedInstance.h"
#include "World3D/Object/Model/Animation/BoneModifier.h"
#include "World3D/Camera/CameraManager.h"
#include "GameObject/Camera/GameCamera.h"
#include "GameObject/Character/Enemy/Component/EnemyHitbox.h"
#include "GameObject/Character/Enemy/GruntMelee/GruntMeleeWeapon.h"
#include "Audio/SoundManager.h"
#include "Audio/GameSoundLibrary.h"

#include <numbers>
#include <algorithm>

#include "Input/Input.h"

Player::Player(std::string objectName) : Object3d(objectName) {
	Object3d::Initialize();

	// スキンモデルとして読んでおく
	ModelManager::GetInstance().LoadSkinnedModel(kModelName);
	ModelManager::GetInstance().LoadModel("Sword");

	// レンダラーの生成
	RendererManager::GetInstance().AddRenderer(std::make_unique<ModelRenderer>(kRendererName, kModelName));

	AddRenderer(RendererManager::GetInstance().FindRender(kRendererName));
	// 縮めたうえで足元がコライダーの底に来るように下げる
	GetRenderer(kRendererName)->GetWorldTransform()->GetScale() = {kModelScale, kModelScale, kModelScale};
	GetRenderer(kRendererName)->GetWorldTransform()->GetTranslation().y += kModelOffsetY;

	// StateMachine生成
	stateMachine_ = std::make_unique<PlayerStateMachine>();
	// ステートをセットしてcurrentに登録
	stateMachine_->SetFirstState("Idle", std::make_unique<PlayerStateIdle>());
	// 各ステートを登録
	stateMachine_->AddState("Move", std::make_unique<PlayerStateMove>());
	stateMachine_->AddState("Jump", std::make_unique<PlayerStateJump>());
	stateMachine_->AddState("Air", std::make_unique<PlayerStateAir>());
	stateMachine_->AddState("Death", std::make_unique<PlayerStateDeath>());
	stateMachine_->AddState("Clear", std::make_unique<PlayerStateClear>());
	stateMachine_->AddState("Knockback", std::make_unique<PlayerStateKnockBack>());
	// 回避 → ダッシュ は1つの連続した移動アクション。ジャスト回避はその途中に割り込む
	stateMachine_->AddState("Dodge", std::make_unique<PlayerStateDodge>());
	stateMachine_->AddState("Dash", std::make_unique<PlayerStateDash>());
	stateMachine_->AddState("JustDodge", std::make_unique<PlayerStateJustDodge>());
}

void Player::Initialize() {
	combat_ = std::make_unique<PlayerCombat>();
	combat_->Initialize(this);

	GetCollider(name_)->category_ = CollisionCategory::Player;
	// 武器のレンダラー生成
	RendererManager::GetInstance().AddRenderer(std::make_unique<ModelRenderer>("PlayerWeapon", "Sword"));
	// 武器用のコライダー生成
	CollisionManager::GetInstance().AddCollider(std::make_unique<OBBCollider>("WeaponCollider"));
	// 武器を生成
	weapon_ = std::make_unique<PlayerWeapon>("PlayerWeapon");
	// 武器にレンダラーを追加
	weapon_->AddRenderer(RendererManager::GetInstance().FindRender("PlayerWeapon"));
	// 武器にコライダーを追加
	weapon_->AddCollider(CollisionManager::GetInstance().FindCollider("WeaponCollider"));
	// 武器の初期化
	weapon_->Initialize();
	// 武器のワールドトランスフォームをプレイヤーの子にする
	weapon_->GetWorldTransform()->SetParent(GetWorldTransform());
	// プレイヤークラスのポインタを武器クラスに渡す
	weapon_->SetPlayer(this);
	// コンボの合間は剣を手のボーンへ持たせる
	weapon_->InitializeGrip(GetRenderer(kRendererName));
	// 逆に、振っている間は腕の方を剣へ向ける（剣は制御点のまま動かさない）
	armIk_.Initialize(GetRenderer(kRendererName));

	scoreManager = std::make_unique<StylishScoreManager>();
	scoreManager->Initialize();

	weapon_->SetScoreManager(scoreManager.get());

	// HPバー（左上）。ハートを並べていた頃と同じくここで作るので、ポーズの暗幕より奥に描かれる
	healthBar_ = std::make_unique<PlayerHealthBar>();
	healthBar_->Initialize(maxHp_);

	hitStop_ = std::make_unique<HitStop>();

	// 攻撃ヒット時のポストエフェクト。被弾ビネットより前にチェーンさせたいので先に登録する
	hitPostEffect_ = std::make_unique<HitPostEffect>();
	hitPostEffect_->Initialize();

	hitVignette_ = std::make_unique<HitVignetteEffect>();
	hitVignette_->Initialize();

	// プレイヤーに追従するポイントライト（攻撃ヒット時にフラッシュする）
	characterLight_ = std::make_unique<CharacterLight>();
	characterLight_->Initialize("PlayerLight", Vector4{0.45f, 0.65f, 1.0f, 1.0f});

	// 被弾時に体と武器を一瞬光らせる。体だけだと剣が暗いまま浮くので武器も対象に入れる
	hitFlash_ = std::make_unique<HitFlashComponent>();
	hitFlash_->AddRenderer(GetRenderer(kRendererName));
	hitFlash_->AddRenderer(weapon_->GetRenderer("PlayerWeapon"));

	// 死亡演出(ポストエフェクトはシーンをまたぐので切った状態へ戻す)
	deathScreen_ = std::make_unique<DeathScreenEffect>();
	deathScreen_->Initialize();

	// 最後に体と武器を溶かして消す。縁の色はプレイヤーのライトに合わせた青白
	deathDissolve_ = std::make_unique<DissolveOutEffect>();
	deathDissolve_->AddRenderer(GetRenderer(kRendererName));
	deathDissolve_->AddRenderer(weapon_->GetRenderer("PlayerWeapon"));
	deathDissolve_->SetEdgeColor({0.45f, 0.75f, 1.0f, 6.0f});
	// ディゾルブの上書きを解除しておく
	deathDissolve_->Reset();

	hudAlpha_ = 1.0f;

	// 回避・ダッシュ
	dodgeParams_.RegisterAndLoad();
	dodgeRuntime_ = PlayerDodgeRuntime{};
	dodgeInvincibleTimer_ = 0.0f;
	dodgeCooldownTimer_ = 0.0f;
	justDodgeSlowTimer_ = 0.0f;

	// 回避・ダッシュ中の残像。武器の軌跡と同じリボンの仕組みを、体の中心に沿って引いている
	dodgeTrail_ = std::make_unique<WeaponTrail>();
	dodgeTrail_->Initialize();
	dodgeTrail_->SetLifetime(dodgeParams_.trailLifetime);
	dodgeTrailActive_ = false;

	justDodgeEffect_ = std::make_unique<JustDodgeEffect>();
	justDodgeEffect_->Initialize();

	// 剣の攻撃演出（軌跡・刀身の光・溜め・技ごとの追加演出）。VFX は未登録のものだけ読む
	PlayerAttackEffect::LoadVfx();
	attackEffect_ = std::make_unique<PlayerAttackEffect>();
	attackEffect_->Initialize(this);
}

// 再生するクリップを毎フレーム決め直す
void Player::UpdateAnimation() {
	AnimationPlayer* anim = GetAnimationPlayer();
	if (!anim) return;

	// 攻撃中は斬りモーションを最優先
	if (combat_ && combat_->IsAttacking()) {
		const PlayerStateAttack* attack = combat_->GetCurrentAttack();
		const std::string& attackName = combat_->GetCurrentAttackName();
		const bool isNewSwing = (attackName != lastAttackName_);
		lastAttackName_ = attackName;

		// 攻撃エディタの値をそのまま見る
		const AttackData& motion = attack ? attack->GetBaseAttackData() : GetAttackData();

		// 攻撃ごとのクリップ。空なら共通の斬りクリップ
		static const std::string kDefaultAttackClip = kClipAttack;
		const std::string& clipName = motion.animClip.empty() ? kDefaultAttackClip : motion.animClip;
		anim->Play(clipName, false, motion.animBlendTime, isNewSwing);

		// 攻撃ごとのボーン補正（1本しかない斬りクリップに技ごとの差を付ける）
		UpdateAttackPose(attack, motion);

		// 溜め攻撃の溜め中は、構えた姿勢のまま止めておく
		if (combat_->IsCharging()) {
			anim->SetSpeed(0.0f);
			return;
		}

		// 体の振り切る瞬間が武器の振り抜きと重なるように再生速度を決める
		// GetDuration() は必ず Play の後に取ること
		const AttackData data = GetAttackData();
		const float weaponImpact = data.preDelay + data.attackDuration * 0.5f;
		// 振り切る位置はクリップごとに違うので、攻撃側で上書きできるようにしてある
		const float impactRatio = (motion.animImpactRatio > 0.0f) ? motion.animImpactRatio : kAttackClipImpactRatio;
		const float clipImpact = anim->GetDuration() * impactRatio;
		float speed = (weaponImpact > 0.01f && clipImpact > 0.01f) ? (clipImpact / weaponImpact) : 1.0f;
		// 攻撃ごとの微調整（1.0 で自動のまま）
		speed *= (motion.animSpeedScale > 0.01f) ? motion.animSpeedScale : 1.0f;
		anim->SetSpeed(std::clamp(speed, kAttackSpeedMin, kAttackSpeedMax));
		return;
	}
	lastAttackName_.clear();
	anim->SetSpeed(1.0f);
	// 攻撃が終わったら補正を外す。残すと待機モーションが歪んだままになる
	UpdateAttackPose(nullptr, AttackData{});

	// 通常時はステート名で決める
	const PlayerStateBase* state = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	const std::string name = state ? state->GetDebugName() : "Idle";

	if (name == "Death") {
		anim->Play(kClipDeath, false, 0.15f);
	} else if (name == "Clear") {
		anim->Play(kClipClear, true, 0.25f);
	} else if (name == "Knockback") {
		anim->Play(kClipKnockBack, false, 0.05f);
	} else if (name == "Dodge" || name == "JustDodge") {
		// ノックバックと同じ前転クリップなので、回避で入り直したときは頭から出し直す
		anim->Play(kClipDodge, false, 0.05f, dodgeAnimRestart_);
		dodgeAnimRestart_ = false;
		// 前転クリップは回避時間(0.25秒)より長いので、収まるように速める
		const float duration = anim->GetDuration();
		const float speed = (duration > 0.01f && dodgeParams_.dodgeDuration > 0.01f) ? duration / dodgeParams_.dodgeDuration : 1.0f;
		anim->SetSpeed(std::clamp(speed, kDodgeSpeedMin, kDodgeSpeedMax));
	} else if (name == "Dash") {
		anim->Play(kClipDash, true, 0.12f);
		anim->SetSpeed(kDashClipSpeed);
	} else if (name == "Jump" || name == "Air") {
		anim->Play(kClipJump, false, 0.1f);
	} else if (name == "Move") {
		anim->Play(kClipMove, true, 0.15f);
	} else {
		anim->Play(kClipIdle, true, 0.2f);
	}
}

AnimationPlayer* Player::GetAnimationPlayer() {
	BaseRenderer* renderer = GetRenderer(kRendererName);
	if (!renderer) return nullptr;
	// 静的モデルに戻した場合はスキンインスタンスが無いので、その場合は素通りさせる
	SkinnedInstance* instance = renderer->GetSkinnedInstance();
	return instance ? instance->GetPlayer() : nullptr;
}

BoneModifier* Player::GetBoneModifier() {
	BaseRenderer* renderer = GetRenderer(kRendererName);
	if (!renderer) return nullptr;
	SkinnedInstance* instance = renderer->GetSkinnedInstance();
	return instance ? instance->GetBoneModifier() : nullptr;
}

namespace {
	// 攻撃の進み具合から補正の強さを出す
	float AttackPoseEnvelope(float progress, float fadeIn, float fadeOut) {
		// smoothstep。端の速度が 0 になるので、直線で繋ぐより折れ目が出ない
		auto smooth = [](float t) {
			t = std::clamp(t, 0.0f, 1.0f);
			return t * t * (3.0f - 2.0f * t);
			};

		float weight = 1.0f;
		if (fadeIn > 0.001f) {
			weight = (std::min)(weight, smooth(progress / fadeIn));
		}
		if (fadeOut > 0.001f) {
			weight = (std::min)(weight, smooth((1.0f - progress) / fadeOut));
		}
		return weight;
	}
}

void Player::UpdateAttackPose(const PlayerStateAttack* attack, const AttackData& motion) {
	BoneModifier* modifier = GetBoneModifier();
	if (!modifier) return;

	// 登録は使い捨て。毎フレーム作り直すので、消し忘れで前の技の補正が残ることがない
	modifier->Clear();

	if (!attack || motion.bonePoses.empty()) return;

	const float envelope = AttackPoseEnvelope(attack->GetMotionProgress(), motion.poseFadeIn, motion.poseFadeOut);
	if (envelope <= 0.001f) return;

	modifier->SetGlobalWeight(envelope);
	for (const AttackBonePose& pose : motion.bonePoses) {
		if (pose.boneName.empty()) continue;
		modifier->SetEuler(pose.boneName, pose.euler, pose.weight, static_cast<BoneRotationSpace>(std::clamp(pose.space, 0, 2)));
	}
}

bool Player::IsSwinging() const {
	if (!combat_) return false;
	// 硬直・派生待ちの間は剣を手へ戻す
	if (const PlayerStateAttack* attack = combat_->GetCurrentAttack()) {
		return attack->IsSwingPhase();
	}
#ifdef _DEBUG
	// エディタの攻撃プレビュー中は手に持たせない
	const AttackPlayer* attackPlayer = combat_->GetAttackPlayer();
	return attackPlayer && attackPlayer->IsPlaying();
#else
	return false;
#endif
}

PlayerWeapon::HoldMode Player::ResolveWeaponHold() const {
	using HoldMode = PlayerWeapon::HoldMode;
	if (IsSwinging()) return HoldMode::Swing;
	if (!combat_) return HoldMode::Back;

	// 納刀モーションを振り終えたら手に戻さない
	if (const PlayerStateAttack* attack = combat_->GetCurrentAttack()) {
		return combat_->IsSheatheAttack(*attack) ? HoldMode::Back : HoldMode::Hand;
	}
	// 技と技のあいだ（次の技か納刀モーションを待っている間）もまだ抜いたまま
	if (combat_->IsWaitingForNextCombo()) return HoldMode::Hand;

	// 攻撃していない。回避・被弾でコンボが切られて納刀モーションが出なかったときも、
	// ここで背中へ回していく
	return HoldMode::Back;
}

bool Player::IsDying() const {
	const PlayerStateBase* current = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	return current && std::string(current->GetDebugName()) == "Death";
}

void Player::UpdateMovementSound() {
	SoundManager& sound = SoundManager::GetInstance();

	// 足音
	const PlayerStateBase* state = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	const std::string stateName = state ? state->GetDebugName() : "";
	const bool walking = (stateName == "Move") && !combat_->IsAttacking();

	if (walking) {
		if (footstep_.Update(GetWorldTransform()->GetTranslation(), onGround_, GetAnimationPlayer())) {
			// 左右でピッチを変える。同じ音が等間隔で続くと機械的に聞こえる
			SEPlayParams params;
			params.name = GameSound::kPlayerFootstep;
			params.volume = 0.5f;
			params.pitch = footstep_.IsRightFoot() ? 1.06f : 0.95f;
			sound.PlaySE(params);
		}
	} else {
		footstep_.Reset();
	}

	// HPが少ないときの心音(ループなので必ず止めること)
	const bool lowHealth = (hp_ > 0) && (static_cast<float>(hp_) <= static_cast<float>(maxHp_) * PlayerHealthBar::kLowHealthRatio) && !IsDying() && !isDeathFinished_;
	if (lowHealth && lowHealthVoice_ < 0) {
		SEPlayParams params;
		params.name = GameSound::kPlayerLowHealth;
		params.volume = 0.55f;
		params.loop = true;
		lowHealthVoice_ = sound.PlaySE(params);
	} else if (!lowHealth && lowHealthVoice_ >= 0) {
		sound.StopSE(lowHealthVoice_);
		lowHealthVoice_ = -1;
	}
}

void Player::Update(float deltaTime) {
	// 入力とロックオンが未接続の間は動かさない
	if (!input_ || !lockOn_) {
		Object3d::Update(deltaTime);
		return;
	}

	// 死亡演出中は実時間で進める
	if (IsDying()) {
		deltaTime = DeltaTime::GetDeltaTime();
	}

	// 回避・ダッシュの調整値はエディタから触れるよう毎フレーム読み直す
	dodgeParams_.Apply();

	// ジャスト回避のスローモーションは実時間で数える(ポーズ中は止める)
	const float realDelta = (deltaTime > 0.0f) ? DeltaTime::GetDeltaTime() : 0.0f;
	if (justDodgeSlowTimer_ > 0.0f) {
		justDodgeSlowTimer_ -= realDelta;
	}
	justDodgeEffect_->Update(realDelta);

	hitStop_->Update(deltaTime);
	float dt = deltaTime * hitStop_->GetTimeScale();
	// パーティクルなど自分でヒットストップを持たない系統にも時間停止を伝える
	TimeManager::RequestGameTimeScale(hitStop_->GetTimeScale());
	// ジャスト回避のスローもパーティクル・アニメーションへ伝える（最も遅い要求が採用される）
	TimeManager::RequestGameTimeScale(GetWorldTimeScale());

	// Rキーを押したら死亡演出が流れる ← デバッグ用
	if (Input::GetInstance().TriggerKey(DIK_R)) {
		ChangeState("Death");
	}

	// 実時間ではなくシーンの時間で進める。実時間だとポーズ中もスコアが減っていた
	scoreManager->Update(deltaTime);

	LockOn();

	// 無敵時間のカウントダウン
	if (invincibleTimer_ > 0.0f) {
		invincibleTimer_ -= dt;
	}
	// 回避の無敵とクールダウン
	if (dodgeInvincibleTimer_ > 0.0f) {
		dodgeInvincibleTimer_ -= dt;
	}
	if (dodgeCooldownTimer_ > 0.0f) {
		dodgeCooldownTimer_ -= dt;
	}

	// 被弾ビネットの更新
	hitVignette_->Update(dt);

	// ヒット時のポストエフェクトはヒットストップ中も実時間で減衰させる
	hitPostEffect_->Update(deltaTime);

	weapon_->Update(dt);

	// 回避・ダッシュの残像
	dodgeTrailActive_ = IsDodging() || IsDashing();
	if (dodgeTrailActive_) {
		const Vector3 pos = GetWorldTransform()->GetTranslation();
		dodgeTrail_->AddPoint(pos + Vector3{0.0f, kTrailTopOffsetY, 0.0f}, pos + Vector3{0.0f, kTrailBottomOffsetY, 0.0f});
	}
	dodgeTrail_->Update(dt);

	// ノックバック中は戦闘状態に関わらず常にステートを更新する
	bool isKnockbackState = (stateMachine_->GetCurrentState() && std::string(stateMachine_->GetCurrentState()->GetDebugName()) == "Knockback");
	if (isKnockbackState) {
		stateMachine_->UpdateCurrentState(*this, dt);
	} else if (!combat_->IsAttacking()) {
		stateMachine_->UpdateCurrentState(*this, dt);
	}
	combat_->Update(dt);
	// 入力に応じたコマンドを実行
	for (auto& cmd : input_->GetCommands()) {
		ExecuteCommand(cmd);
	}

	// クリップを決める(Object3d::Update の手前で呼ぶこと)
	UpdateAnimation();

	// 振っている間は腕を剣の柄へ向ける(Object3d::Update の手前で呼ぶこと)
	{
		Vector3 holdPosition{};
		Quaternion holdRotation{};
		weapon_->GetHoldPoseLocal(holdPosition, holdRotation);
		armIk_.Update(IsSwinging(), holdPosition, holdRotation, dt);
	}

	// 足音と心音。クリップが決まった後に呼ぶ（足音がアニメーションイベントを見るため）
	UpdateMovementSound();

	// ノックバックの速度を進める。敵と同じ部品・同じ減衰の式を使う
	knockback_.SetGrounded(onGround_);
	knockback_.Update(dt, kGravity);

	// 移動処理
	GetWorldTransform()->GetTranslation() += (velocity_ + knockback_.GetVelocity()) * dt;
	velocity_ += acceleration_ * dt;

	Object3d::Update(dt);

	// 移動範囲が設定されていれば範囲内にクランプする
	if (hasMovementBounds_) {
		Vector3& pos = GetWorldTransform()->GetTranslation();
		Vector3 inwardNormal{};
		if (movementBounds_.ClampPosition(pos, inwardNormal)) {
			// 壁の外を向いているノックバック速度を削る
			// 残すと押し戻されながら飛び続け、境界に貼り付いたまま操作不能になる
			knockback_.CancelOutward(inwardNormal);
		}
	}

	// キャラクター追従ライトの更新（ヒットストップ中はフラッシュの減衰も止まる）
	characterLight_->Update(GetWorldTransform()->GetTranslation(), dt);

	// 剣の置き場所を決める
	{
		// 背負う姿勢は納刀モーションの最後の制御点（攻撃エディタで直せばそのまま反映される）
		Vector3 backPosition{};
		Vector3 backRotation{};
		if (combat_->GetSheathePose(backPosition, backRotation)) {
			weapon_->SetBackPose(backPosition, backRotation);
		}
		weapon_->SetHoldMode(ResolveWeaponHold());
		weapon_->UpdateGrip(dt);
	}

#ifdef _DEBUG
	// 腕IKのデバッグ表示
	armIk_.DrawDebug(GetWorldTransform());
#endif // _DEBUG

	// 剣の攻撃演出(被弾フラッシュより前に呼ぶ)
	weapon_->UpdateTransformOnly();
	attackEffect_->Update(dt);

	// 被弾フラッシュ。dt（ヒットストップ適用後）で進めるので、時間が止まっている間は白いまま保持される
	hitFlash_->Update(dt);

	// 接地フラグを毎フレーム切っておく(切る前に値を写しておく)
	groundedForActions_ = onGround_;
	onGround_ = false;

	// HPバー。死亡演出中は hudAlpha_ が下がってフェードアウトする
	healthBar_->Update((std::max)(hp_, int32_t(0)), maxHp_, hudAlpha_);
}

void Player::Draw() {
	weapon_->Draw();
	Object3d::Draw();

}

void Player::DrawEffect() {
	combat_->Draw();
	// 剣の軌跡（ブレ・太い帯・刃先の光る帯）
	attackEffect_->Draw();
	dodgeTrail_->Draw();
}

void Player::DrawUI() {

}


void Player::ChangeState(const std::string& stateName) {
	stateMachine_->ChangeState(*this, stateName);
}

void Player::ExecuteCommand(const PlayerCommand& command) {
	// デス状態では全コマンドを無視する
	auto* cur = stateMachine_->GetCurrentState();
	if (cur && std::string(cur->GetDebugName()) == "Death") return;

	// 回避だけは攻撃中でもここで処理する
	if (command.action == PlayerAction::Dodge) {
		if (CanStartDodge()) {
			combat_->InterruptCombat();
			ChangeState("Dodge");
			// 回避のチュートリアル。ジャスト回避で Dodge に入り直す経路は数えないよう、入力で始めたときだけ進める
			if (tutorialService_) {
				tutorialService_->StepTutorial(TutorialState::Dodge);
			}
		}
		return;
	}

	// 回避・ダッシュ中に攻撃へ移るなら先に移動ステートを畳む
	if (command.action == PlayerAction::Attack && (IsDodging() || IsDashing())) {
		velocity_.x = 0.0f;
		velocity_.z = 0.0f;
		ChangeState("Idle");
	}

	if (!combat_->IsAttacking()) {
		stateMachine_->ExecuteCommand(*this, command);
	}
	combat_->ExecuteCommand(command);
}

bool Player::IsDodging() const {
	const PlayerStateBase* current = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	if (!current) return false;
	const std::string name = current->GetDebugName();
	return name == "Dodge" || name == "JustDodge";
}

bool Player::IsDashing() const {
	const PlayerStateBase* current = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	return current && std::string(current->GetDebugName()) == "Dash";
}

float Player::GetWorldTimeScale() const {
	return (justDodgeSlowTimer_ > 0.0f) ? dodgeParams_.justDodgeTimeScale : 1.0f;
}

bool Player::CanStartDodge(bool /*onGround*/) const {
	if (dodgeCooldownTimer_ > 0.0f) return false;
	// 空中でも回避できる

	const PlayerStateBase* current = stateMachine_ ? stateMachine_->GetCurrentState() : nullptr;
	if (!current) return false;

	// 回避中の再入力は無視（ダッシュ中は方向を変える手段として許可する）
	const std::string name = current->GetDebugName();
	if (name == "Death" || name == "Clear" || name == "Knockback") return false;
	if (name == "Dodge" || name == "JustDodge") return false;

	return true;
}

Vector3 Player::CalcDodgeDirection() {
	// スティックが入っていれば画面基準の入力方向
	const Vector3 inputDir = GetMoveDirection();
	if (Length(inputDir) > 0.01f) return inputDir;

	// 入力が無ければキャラクターの前方向。このモデルの正面はローカル +Z
	Vector3 forward = TransformNormal(Vector3{0.0f, 0.0f, 1.0f}, GetWorldTransform()->GetMatWorld());
	forward.y = 0.0f;
	const float length = Length(forward);
	return (length > 0.0001f) ? forward * (1.0f / length) : Vector3{0.0f, 0.0f, 1.0f};
}

void Player::FaceDirection(const Vector3& direction) {
	// ロックオン中は敵の方を向いたまま横へ滑ってほしいので向きは変えない
	if (lockOn_ && lockOn_->IsLockOn()) return;
	if (Length(direction) < 0.001f) return;

	// Rotate() と同じく、LookRotation へ渡す前にXを反転させる
	Vector3 dir = direction;
	dir.x *= -1.0f;
	GetWorldTransform()->GetRotation() = LookRotation(dir);
}

void Player::OnDodgeStart() {
	const PlayerDodgeParams& params = dodgeParams_;

	dodgeInvincibleTimer_ = params.invincibleTime;
	dodgeCooldownTimer_ = params.dodgeDuration + params.cooldown;
	dodgeAnimRestart_ = true;

	// 残像
	dodgeTrail_->Clear();
	dodgeTrail_->SetLifetime(params.trailLifetime);
	dodgeTrail_->SetTintColor({0.30f, 0.65f, 1.0f, 0.85f});

	// 足元の砂埃。回避方向の逆へ舞わせる。空中回避では蹴る地面が無いので出さない
	if (onGround_) {
		const Vector3 feet = GetWorldTransform()->GetTranslation() + Vector3{0.0f, kModelOffsetY, 0.0f};
		ParticleManager::GetInstance().PlayVFX("DodgeDust", feet, dodgeRuntime_.direction * -1.0f);
	}

	SoundManager::GetInstance().PlaySE(GameSound::kDodge, 0.6f);

	// 回避では追従ライトのフラッシュを焚かない
}

void Player::OnDashStart() {
	const PlayerDodgeParams& params = dodgeParams_;

	// 残像を強くする。回避との差をここではっきり付ける
	dodgeTrail_->SetLifetime(params.trailLifetime * 1.6f);
	dodgeTrail_->SetTintColor({0.55f, 0.85f, 1.0f, 1.0f});

	SoundManager::GetInstance().PlaySE(GameSound::kDash, 0.7f);

	// ダッシュ開始の瞬間だけ画角を広げる
	if (auto* camera = dynamic_cast<GameCamera*>(CameraManager::GetInstance().GetActiveCamera())) {
		camera->AddFovPunch(params.dashFovPunch);
	}
}

void Player::OnJustDodge() {
	const PlayerDodgeParams& params = dodgeParams_;

	dodgeRuntime_.justDodgePending = false;
	dodgeRuntime_.justDodgeUsed = true;

	// ダメージは TakeDamage 側で既に弾いている。ここは無敵の延長と演出だけ
	dodgeInvincibleTimer_ += params.justDodgeInvincibleAdd;
	justDodgeSlowTimer_ = params.justDodgeSlowTime;

	// 衝撃波は「攻撃してきた側 → プレイヤー」の向きに立てる
	const Vector3 playerPos = GetWorldTransform()->GetTranslation();
	Vector3 fromAttacker = playerPos - dodgeRuntime_.justDodgeInfo.attackerPosition;
	fromAttacker.y = 0.0f;
	const float length = Length(fromAttacker);
	const Vector3 direction = (length > 0.001f) ? fromAttacker * (1.0f / length) : Vector3{0.0f, 1.0f, 0.0f};

	justDodgeEffect_->Play(playerPos, direction, params.justDodgeShake);
	characterLight_->Flash();
	hitFlash_->Start();
}

Vector3 Player::GetMoveDirection() const {
	BaseCamera* camera = CameraManager::GetInstance().GetActiveCamera();
	if (!camera) return {};
	// 入力のcontext
	const PlayerInputContext& context = input_->GetContext();
	// 移動中じゃなければ処理しない
	if (!context.isMove) return {};

	// 入力方向を取得
	Vector3 inputDir = {context.move.x, 0.0f, context.move.y};
	// 大きさが小さければ処理しない
	if (Length(inputDir) < 0.01f) return {};
	// 入力方向を正規化
	inputDir = Normalize(inputDir);
	// カメラ基準で移動させる
	// カメラの前方向を取得
	Vector3 camForward = camera->GetForward();
	camForward.y = 0.0f;
	camForward = Normalize(camForward);
	// カメラの右方向を取得
	Vector3 camRight = camera->GetRight();
	camRight.y = 0.0f;
	camRight = Normalize(camRight);
	// カメラの向きと入力方向から移動方向を作成
	Vector3 moveDir = camRight * inputDir.x + camForward * inputDir.z;
	// 正規化して返す
	return Normalize(moveDir);
}

void Player::Move(Vector3 moveDir, float) {
	// y軸の速度はそのままにしておく
	float velocityY = velocity_.y;

	// ロックオン中は後ろへ下がるときだけ遅くする
	float speed = moveSpeed_;
	if (lockOn_->IsLockOn()) {
		const Vector2& stick = input_->GetContext().move;
		const float stickLength = std::sqrt(stick.x * stick.x + stick.y * stick.y);
		if (stickLength > 0.01f) {
			// 真後ろで 1、真横より前なら 0
			const float backAmount = (std::max)(0.0f, -stick.y / stickLength);
			speed *= 1.0f + (kLockOnBackSpeedRate - 1.0f) * backAmount;
		}
	}

	velocity_ = moveDir * speed;
	velocity_.y = velocityY;
}

Vector3 Player::GetForward() {
	Vector3 forward = TransformNormal({0.0f, 0.0f, 1.0f}, GetWorldTransform()->GetMatWorld());
	// Rotate() / LockOn() が LookRotation に渡す前に X を反転しているぶんを戻す
	forward.x *= -1.0f;
	forward.y = 0.0f;
	if (Length(forward) < 0.001f) return {0.0f, 0.0f, 1.0f};
	return Normalize(forward);
}

void Player::Rotate(Vector3 moveDir, float deltaTime) {
	// ロックオンしているなら回転させない
	if (lockOn_->IsLockOn()) return;
	// 移動方向が無ければ処理しない
	if (Length(moveDir) < 0.001f) return;

	moveDir.x *= -1.0f;
	// 移動方向から目標の回転を作成
	Quaternion targetRot = LookRotation(moveDir);
	// 現在の回転を取得
	Quaternion& currentRot = GetWorldTransform()->GetRotation();
	// 補完して回転を更新
	currentRot = Slerp(currentRot, targetRot, rotateSpeed_ * deltaTime);
}

void Player::LockOn() {
	if (lockOn_->IsLockOn()) {
		// 現在のターゲットを取得
		auto* target = lockOn_->GetCurrentTarget();
		if (!target) return;
		// ターゲットへのベクトルを計算
		Vector3 toTarget = target->GetWorldPosition() - GetWorldTransform()->GetTranslation();
		// 向くのは水平方向だけ
		toTarget.y = 0.0f;
		const float length = Length(toTarget);
		// 真上・真下にいるときは向きが決まらない（正規化で0除算になる）ので、今の向きを保つ
		if (length < 0.001f) return;

		// ターゲット方向に向く
		Vector3 direction = toTarget * (1.0f / length);
		direction.x *= -1.0f;
		Quaternion lookRot = LookRotation(direction);
		// 回転を適用
		GetWorldTransform()->GetRotation() = lookRot;
	}
}

void Player::TakeDamage(const DamageInfo& info) {
	// デス状態・無敵時間中は被ダメージなし
	auto* cur = stateMachine_->GetCurrentState();
	if (cur && std::string(cur->GetDebugName()) == "Death") return;

	// 優先順位は ジャスト回避 ＞ 通常無敵 ＞ 被弾
	if (IsDodging() && !dodgeRuntime_.justDodgeUsed) {
		dodgeRuntime_.justDodgePending = true;
		dodgeRuntime_.justDodgeInfo = info;
		return;
	}

	if (invincibleTimer_ > 0.0f) return;
	// 回避の無敵。ジャスト回避を使い切った後やダッシュへ移った後も、残っている間は当たらない
	if (dodgeInvincibleTimer_ > 0.0f) return;
	// トレーニングの常時無敵。のけぞりも出さず、敵の攻撃を素通りさせる
	if (invincible_) return;

	hp_ -= static_cast<int32_t>(info.damage);

	// 軽被弾／強被弾の切り分け
	heavyHit_ = (info.knockback.power >= kHeavyHitPowerThreshold) || (info.knockback.type != ReactionType::HitStun && info.knockback.verticalPower > 0.0f);
	invincibleTimer_ = heavyHit_ ? kHeavyHitInvincibleTime : kLightHitInvincibleTime;

	pendingDamageInfo_ = info;

	// 被弾ペナルティ：スタイルポイントを減らしコンボを打ち切る
	if (scoreManager) {
		scoreManager->OnDamage();
	}

	// 被弾の音。吹き飛ばされたかどうかで鳴らし分ける（heavyHit_ は上で決まっている）
	SoundManager::GetInstance().PlaySE(heavyHit_ ? GameSound::kPlayerDamageHeavy : GameSound::kPlayerDamage, 0.85f);

	// 被弾ビネットフラッシュ
	hitVignette_->Play();
	// 敵の攻撃がヒットしたのでライトを強く光らせる
	characterLight_->Flash();
	// 体と武器も一瞬光らせる（画面端のビネットだけだと、被弾した本人が分かりにくい）
	hitFlash_->Start();

	// 攻撃を強制中断
	combat_->InterruptCombat();

	if (hp_ <= 0.0f) {
		// とどめの一撃
		hitStop_->Start(kDeathHitStopTime, kDeathHitStopIntensity, HitStopStrength::Heavy);
		// 被弾の赤いビネットは死亡の暗転とぶつかるので止める
		hitVignette_->Stop();
		// ジャスト回避の演出が残っていると、白フラッシュとスローが暗転に食い込む
		justDodgeSlowTimer_ = 0.0f;
		justDodgeEffect_->Stop();
		ChangeState("Death");
	} else {
		// ヒットストップ中は Player::Update の dt が縮むので、実際に飛ぶのは停止が明けてから
		hitStop_->Start(heavyHit_ ? kHeavyHitStopTime : kLightHitStopTime, kHitStopIntensity, heavyHit_ ? HitStopStrength::Medium : HitStopStrength::Light);

		// ノックバックの速度は Knockback ステートではなく共通の部品が持つ
		knockback_.SetGrounded(onGround_);
		if (knockback_.IsActive()) {
			knockback_.AddHit(info.knockback, info.direction);
		} else {
			knockback_.Begin(info.knockback, info.direction, velocity_);
		}

		stateMachine_->ChangeState(*this, "Knockback");
	}
}

void Player::OnCollisionEnter(BaseCollider* other) {
	// 敵の武器に当たったら被ダメージ
	if (other->category_ == CollisionCategory::EnemyWeapon) {
		if (!other->owner_) return;

		// 攻撃してきた側のワールド座標
		const Vector3 attackerPos = other->owner_->GetWorldTransform()->GetWorldPos();
		const Vector3 playerPos = GetWorldTransform()->GetTranslation();

		// ダメージは当たった判定の側が持っている
		DamageInfo raw;
		if (auto* hitbox = dynamic_cast<EnemyHitbox*>(other->owner_)) {
			raw = hitbox->GetDamageInfo();
		} else if (auto* sword = dynamic_cast<GruntMeleeWeapon*>(other->owner_)) {
			raw = sword->GetDamageInfo();
		} else {
			// どちらでもない敵の武器（新しく足した敵など）。雑魚の剣と同じ強さにしておく
			raw.damage = GruntMeleeWeapon::kDamage;
			raw.knockback.type = ReactionType::Knockback;
			raw.knockback.power = 15.0f;
			raw.knockback.verticalPower = 15.0f * 0.4f;
			raw.knockback.stunTime = 0.7f;
		}
		raw.hitPosition = playerPos;

		// 方向と耐性の解決は敵を殴るときと同じ処理に通す
		CombatHit::Attacker attacker;
		attacker.position = attackerPos;
		// 敵の前方向はローカル -Z（Enemy::GetForward と同じ規約）
		attacker.forward = TransformNormal({0.0f, 0.0f, -1.0f}, other->owner_->GetWorldTransform()->GetMatWorld());
		const CombatHit::Result hit = CombatHit::Resolve(raw, attacker, playerPos, kPlayerKnockbackResistance);

		TakeDamage(hit.info);
		return;
	}

	if (other->category_ == CollisionCategory::Ground) {
		ResolveGroundCollision(other);
	} else if (other->category_ == CollisionCategory::Enemy) {
		ResolveCharacterCollision(other);
	}
}

void Player::OnCollisionStay(BaseCollider* other) {
	if (other->category_ == CollisionCategory::Ground) {
		ResolveGroundCollision(other);
	} else if (other->category_ == CollisionCategory::Enemy) {
		ResolveCharacterCollision(other);
	}
}

void Player::ResolveGroundCollision(BaseCollider* other) {
	BaseCollider* playerCollider = GetCollider("Player");

	PenetrationResult result = CollisionManager::GetInstance().CalculatePenetration(playerCollider, other);
	if (!result.hit) return;

	GetWorldTransform()->GetTranslation() += result.normal * result.depth;

	if (result.normal.y > 0.5f) {
		// 上に当たってる（接地）
		GetWorldTransform()->GetTranslation().y -= 0.1f;

		// ノックバックで浮いていたならここが着地。落下速度を消して水平を弱める
		if (knockback_.IsAirborne() && knockback_.GetVelocity().y <= 0.0f) {
			knockback_.OnLand();
		}
		knockback_.SetGrounded(true);

		onGround_ = true;
	}
}

// 敵とのめり込みは水平方向だけで解消する(MTV のままだと床を貫通する)
void Player::ResolveCharacterCollision(BaseCollider* other) {
	BaseCollider* playerCollider = GetCollider("Player");

	PenetrationResult result = CollisionManager::GetInstance().CalculatePenetration(playerCollider, other, CollisionManager::PenetrationAxis::HorizontalOnly);
	if (!result.hit) return;

	GetWorldTransform()->GetTranslation() += result.normal * result.depth;
}

void Player::OnCollisionExit(BaseCollider* other) {
	other;
}
