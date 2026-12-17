#pragma once
#include "World3D/Object/Object3d.h"
#include "BaseState/EnemyStateBase.h"
#include "GameObject/Effect/HitStop.h"
#include "GameObject/Character/CharacterStructs.h"
#include "GameObject/Character/Combat/KnockbackComponent.h"
#include "GameObject/Character/MovementBounds.h"
#include "GameObject/Character/Enemy/Effect/EnemyAppearanceEffect.h"
#include "GameObject/Effect/CharacterLight.h"
#include "GameObject/Effect/HitFlashComponent.h"
#include <GameObject/LockOn/LockOnTarget.h>

class Player;
class AnimationPlayer;

/// <summary>
/// 敵のライフサイクル
/// </summary>
enum class EnemyLifeState {
	Alive, // 通常の生存状態
	PendingDeath, // 死亡待ち
	Dead, // 死亡演出を始めた（以降は戻らない）
};

/// <summary>
/// 敵キャラクターの基底クラス
/// </summary>
class Enemy : public Object3d {
public:
	Enemy(std::string objectName);
	virtual ~Enemy() override;

	/// <summary>
	/// 接地したときに地面へ沈める量[m](無いと接地判定が明滅する)
	/// </summary>
	static constexpr float kGroundSink = 0.1f;

	/// <summary>ノックバック・落下に使う重力[m/s^2]</summary>
	static constexpr float kGravity = -9.8f;

	/// <summary>
	/// 初期化処理
	/// </summary>
	virtual void Initialize() override;

	/// <summary>
	/// 更新処理
	/// </summary>
	virtual void Update(float deltaTime) override;

	/// <summary>
	/// 敵の描画処理
	/// モデルや外見をレンダリングする
	/// </summary>
	virtual void Draw() override;

	/// <summary>
	/// エフェクト描画処理
	/// </summary>
	virtual void DrawEffect();

	void Spawn();

	// 衝突処理

	/// <summary>
	/// 衝突開始時の処理
	/// </summary>
	virtual void OnCollisionEnter([[maybe_unused]] BaseCollider* other) override;

	/// <summary>
	/// 衝突中の処理
	/// 接触中のフレームごとに呼ばれる
	/// </summary>
	virtual void OnCollisionStay([[maybe_unused]] BaseCollider* other) override;

	/// <summary>
	/// 衝突終了時の処理
	/// 接触が解除された際に呼ばれる
	/// </summary>
	virtual void OnCollisionExit([[maybe_unused]] BaseCollider* other) override;

	/// <summary>
	/// プレイヤーの攻撃を受ける(呼ぶのは PlayerWeapon だけ)
	/// </summary>
	/// <returns>受け付けたら true</returns>
	virtual bool ReceivePlayerHit() { return false; }

	// ステート・挙動制御

	/// <summary>
	/// ステートを切り替える(KnockBack に情報を渡すなら先に SetPendingDamageInfo() を呼ぶこと)
	/// </summary>
	void ChangeState(const std::string& stateName);

	/// <summary>
	/// 死亡演出を始める(被弾で HP が 0 になったときは EnterPendingDeath() を使うこと)
	/// </summary>
	void OnDeath();

	/// <summary>
	/// HP が 0 になったときに呼ぶ(コンボと被弾リアクションが終わってから死亡演出へ移る)
	/// </summary>
	void EnterPendingDeath(const Vector3& launchDirection, const KnockbackData& deathLaunch, bool launchedByHit);

	EnemyLifeState GetLifeState() const { return lifeState_; }
	/// <summary>HP が 0 で、コンボ・リアクションの終わりを待っているか</summary>
	bool IsPendingDeath() const { return lifeState_ == EnemyLifeState::PendingDeath; }

	/// <summary>
	/// 被弾リアクションの途中か
	/// </summary>
	bool IsReactionInProgress() const;

	/// <summary>
	/// とどめの一撃で吹き飛ばす初速を与える
	/// </summary>
	void ApplyDeathLaunch(const Vector3& direction, const KnockbackData& knockback);

	/// <summary>
	/// HP が 0 になったときに死亡してよいか(オーバーライドするときもこの実装を AND で残すこと)
	/// </summary>
	virtual bool CanDie() const { return !deathSuppressed_; }

	/// <summary>
	/// ノックバック無効中か
	/// </summary>
	virtual bool IsKnockbackImmune() const { return false; }

	// ノックバック

	/// <summary>
	/// ノックバックの速度を持つ部品を取得
	/// </summary>
	KnockbackComponent& GetKnockback() { return knockback_; }
	const KnockbackComponent& GetKnockback() const { return knockback_; }

	/// <summary>
	/// この敵のノックバック耐性
	/// </summary>
	virtual const KnockbackResistance& GetKnockbackResistance() const { return knockbackResistance_; }
	void SetKnockbackResistance(const KnockbackResistance& resistance) { knockbackResistance_ = resistance; }

	/// <summary>
	/// 解決済みのヒット情報を受けてノックバックを始める
	/// </summary>
	void ApplyKnockback(const DamageInfo& info, bool causesReaction);

	/// <summary>そのステートが登録されているか</summary>
	bool HasState(const std::string& stateName) const { return states_.find(stateName) != states_.end(); }

	/// <summary>
	/// スタイルスコアの敵補正倍率
	/// </summary>
	virtual float GetStyleMultiplier() const { return 1.0f; }

	/// <summary>斬られたときの手応えの材質</summary>
	enum class HitMaterial {
		Flesh, // 生身（赤い霧と小さな飛沫。控えめ）
		Bone, // 骨（白い欠片と粉）
		Armor, // 鎧・硬い鱗（金属の火花）
		Wood, // 木（木片）
	};
	virtual HitMaterial GetHitMaterial() const { return HitMaterial::Flesh; }

	/// <summary>
	/// この敵の出現音(空なら鳴らさない)
	/// </summary>
	virtual const char* GetSpawnSound() const { return ""; }
	/// <summary>この敵の死亡音</summary>
	virtual const char* GetDeathSound() const { return ""; }

	/// <summary>
	/// 攻撃行動をしてよいか
	/// </summary>
	virtual bool CanAttack() const { return !attackSuppressed_; }

	// 外部からの行動制御（トレーニングルームなどのデバッグ用途）

	/// <summary>true の間、HP が 0 になっても死なない</summary>
	void SetDeathSuppressed(bool suppress) { deathSuppressed_ = suppress; }
	bool IsDeathSuppressed() const { return deathSuppressed_; }

	/// <summary>true の間、意思決定ステートが攻撃行動を選ばなくなる</summary>
	void SetAttackSuppressed(bool suppress) { attackSuppressed_ = suppress; }
	bool IsAttackSuppressed() const { return attackSuppressed_; }

	/// <summary>
	/// true の間、その場に立たせる
	/// </summary>
	void SetActionSuppressed(bool suppress) { actionSuppressed_ = suppress; }
	bool IsActionSuppressed() const { return actionSuppressed_; }

	/// <summary>
	/// 被弾を記録する(表示用)
	/// </summary>
	void RecordDamage(float amount) {
		++damageHitCount_;
		totalDamageTaken_ += amount;
		lastDamageTaken_ = amount;
	}
	uint32_t GetDamageHitCount() const { return damageHitCount_; }
	float GetTotalDamageTaken() const { return totalDamageTaken_; }
	float GetLastDamageTaken() const { return lastDamageTaken_; }

	bool IsAlive() const { return isAlive_; }

	/// <summary>
	/// 死亡演出に入っているか
	/// </summary>
	bool IsDying() const {
		return appearanceFx_ && (appearanceFx_->IsDying() || appearanceFx_->IsDeathFinished());
	}

	/// <summary>
	/// 出現・死亡演出の再生中かどうか
	/// </summary>
	bool IsAppearanceEffectPlaying() const { return appearanceFx_ && appearanceFx_->IsPlaying(); }

	/// <summary>出現・死亡演出を取得する（武器のレンダラー登録などに使う）</summary>
	EnemyAppearanceEffect* GetAppearanceFx() { return appearanceFx_.get(); }

	/// <summary>
	/// 追従ライトを強く光らせる
	/// </summary>
	void FlashLight() { if (characterLight_) characterLight_->Flash(); }

	/// <summary>
	/// 体を一瞬白く光らせる
	/// </summary>
	void PlayHitFlash() { if (hitFlash_) hitFlash_->Start(); }

	/// <summary>
	/// ヒットフラッシュの対象レンダラーを追加する
	/// </summary>
	void AddHitFlashRenderer(BaseRenderer* renderer) { if (hitFlash_) hitFlash_->AddRenderer(renderer); }

	/// <summary>
	/// KnockBack ステートが参照するダメージ情報をセットする(ChangeState の直前に呼ぶこと)
	/// </summary>
	void SetPendingDamageInfo(const DamageInfo& info) { pendingDamageInfo_ = info; }
	const DamageInfo& GetPendingDamageInfo() const { return pendingDamageInfo_; }

	// Getter / Setter

	/// <summary>
	/// 地面に接地しているかどうかを取得する
	/// </summary>
	bool GetOnGround() const { return onGround_; }
	void SetOnGround(bool flag) { onGround_ = flag; }

	/// <summary>
	/// 体が向いている水平方向(敵の前方向はローカル -Z)
	/// </summary>
	Vector3 GetForward();

	/// <summary>
	/// 足元のワールド座標
	/// </summary>
	Vector3 GetFootPosition();

	/// <summary>
	/// 体の中心のワールド座標
	/// </summary>
	Vector3 GetBodyCenter();

	/// <summary>
	/// プレイヤーのポインタを取得する
	/// </summary>
	Player* GetPlayer() { return player_; }

	/// <summary>
	/// プレイヤーのポインタを設定する
	/// </summary>
	void SetPlayer(Player* player) { player_ = player; }

	/// <summary>
	/// 現在の速度ベクトルを取得する
	/// </summary>
	Vector3 GetVelocity() const { return velocity_; }

	/// <summary>
	/// 現在の速度ベクトルを設定する
	/// </summary>
	void SetVelocity(const Vector3& velocity) { velocity_ = velocity; }

	/// <summary>
	/// 現在の加速度ベクトルを取得する
	/// </summary>
	Vector3 GetAcceleration() const { return acceleration_; }

	/// <summary>
	/// 加速度ベクトルを設定する
	/// </summary>
	void SetAcceleration(const Vector3& acceleration) { acceleration_ = acceleration; }

	/// <summary>
	/// 現在のHPを取得する
	/// </summary>
	float GetHp() const { return hp_; }

	/// <summary>
	/// HPを設定する
	/// </summary>
	void SetHp(float hp) { hp_ = hp; }

	/// <summary>
	/// 残りHPの割合を取得する
	/// </summary>
	float GetHpRatio() const {
		if (maxHp_ <= 0.0f) return 0.0f;
		float ratio = hp_ / maxHp_;
		return ratio < 0.0f ? 0.0f : (ratio > 1.0f ? 1.0f : ratio);
	}

	float GetMaxHp() const { return maxHp_; }

	/// <summary>
	/// 今のステート名
	/// </summary>
	const std::string& GetCurrentStateName() const { return currentStateName_; }

	bool IsActive() const { return isActive_; }
	void SetActive(bool flag) { isActive_ = flag; }

	void SetIsAttack(bool flag) { isAttack_ = flag; }

	void SetupLockOn(LockOnSystem* lockOnSystem);

	/// <summary>
	/// 移動できる範囲を制限する
	/// </summary>
	void SetMovementBounds(const MovementBounds& bounds) {
		movementBounds_ = bounds; hasMovementBounds_ = true;
	}

	/// <summary>移動範囲の制限を解除する</summary>
	void ClearMovementBounds() { hasMovementBounds_ = false; }

	// モデルの向き

	/// <summary>
	/// 体のモデルに掛ける固定の向き補正
	/// 正面が +Z のモデルには Y 軸 180 度を渡す(後ろ向きになったらまずこれを疑うこと)
	/// </summary>
	void SetModelRotationOffset(const Quaternion& offset) {
		modelRotationOffset_ = offset;
		ApplyModelRotation();
	}

	/// <summary>
	/// 被弾リアクションを体のモデルに与える(ステート側はレンダラーの回転を直接書かないこと)
	/// </summary>
	void SetModelReactionRotation(const Quaternion& reaction) {
		modelReactionRotation_ = reaction;
		ApplyModelRotation();
	}

	/// <summary>被弾リアクションの回転を消して、向き補正だけの状態に戻す</summary>
	void ClearModelReactionRotation() { SetModelReactionRotation(Identity()); }

	/// <summary>
	/// 体のモデルに掛ける固定の縦補正
	/// </summary>
	void SetModelGroundOffset(float offset) { modelGroundOffset_ = offset; }

	/// <summary>
	/// 倒れるのに合わせてモデルを沈める量
	/// </summary>
	void SetDeathModelSink(float amount) { deathModelSink_ = amount; }

	// アニメーション

	/// <summary>
	/// ステート名に対して再生するクリップを登録する
	/// </summary>
	void RegisterStateClip(const std::string& stateName, const std::string& clipName, bool loop = true, float impactRatio = 0.5f);

	/// <summary>
	/// 出現演出中に流すクリップ
	/// </summary>
	void SetSpawnClip(const std::string& clipName, bool loop = false) { spawnClip_ = {clipName, loop}; }
	/// <summary>死亡演出中に流すクリップ</summary>
	void SetDeathClip(const std::string& clipName) { deathClip_ = {clipName, false}; }

	/// <summary>
	/// 攻撃モーションを武器の振りに合わせて再生する
	/// </summary>
	void BeginAttackAnimation(float weaponImpactSeconds);
	/// <summary>攻撃が終わって等速に戻す</summary>
	void EndAttackAnimation() { attackFitSeconds_ = 0.0f; attackSpeedOverride_ = 0.0f; }

	/// <summary>
	/// 攻撃クリップの再生速度を直接指定する(AnimationPlayer::SetSpeed は打ち消されるので必ずこちらを通すこと)
	/// </summary>
	void SetAttackAnimationSpeed(float speed) { attackSpeedOverride_ = speed; }
	/// <summary>速度の指定を解除して等速（または攻撃の尺合わせ）に戻す</summary>
	void ClearAttackAnimationSpeed() { attackSpeedOverride_ = 0.0f; }

	// 向き

	/// <summary>
	/// 体の向きを固定する(固定したら必ず UnlockFacing() すること)
	/// </summary>
	void LockFacing(const Vector3& forward);
	void UnlockFacing() { facingLocked_ = false; }
	bool IsFacingLocked() const { return facingLocked_; }

	/// <summary>
	/// プレイヤーへ向き直る速さの上限[度/秒]
	/// </summary>
	void SetFaceTurnSpeed(float degreesPerSecond) { faceTurnSpeed_ = degreesPerSecond; }
	/// <summary>
	/// 向き直りの速さを一時的に上書きする(必ず ClearFaceTurnSpeedOverride() すること)
	/// </summary>
	void SetFaceTurnSpeedOverride(float degreesPerSecond) { faceTurnSpeedOverride_ = degreesPerSecond; }
	void ClearFaceTurnSpeedOverride() { faceTurnSpeedOverride_ = 0.0f; }

	/// <summary>体のアニメーション再生を取得</summary>
	AnimationPlayer* GetAnimationPlayer();

protected:
	/// <summary>
	/// 死亡演出が終わった直後に一度だけ呼ばれる
	/// </summary>
	virtual void OnDeathEffectFinished() {}

	/// <summary>
	/// 死亡待ちに入った瞬間に一度だけ呼ばれる
	/// </summary>
	virtual void OnPendingDeathEntered() {}

	/// <summary>
	/// ノックバック中に壁へぶつかった瞬間に呼ばれる
	/// </summary>
	virtual void OnKnockbackWallHit();

	std::unordered_map<std::string, std::unique_ptr<EnemyStateBase>> states_;
	EnemyStateBase* currentState_ = nullptr;

	// 出現・死亡演出（粒子 + ディゾルブ）
	std::unique_ptr<EnemyAppearanceEffect> appearanceFx_;

	// 敵に追従するポイントライト（被弾時にフラッシュ）
	std::unique_ptr<CharacterLight> characterLight_;

	LockOnTarget lockOnTarget_;

	Player* player_ = nullptr;

	// 移動（意思決定のステートが書く）速度。ノックバックはここには混ぜない
	Vector3 velocity_{};
	Vector3 acceleration_{0.0f, 0.0f, 0.0f};

	// ノックバックの速度
	KnockbackComponent knockback_;
	KnockbackResistance knockbackResistance_{};
	// 壁ヒット演出を1回のノックバックにつき1度だけ出すためのガード
	bool knockbackWallHit_ = false;

	float hp_ = 3.0f;
	float maxHp_ = 3.0f; // 派生クラスで hp_ を変えるときは一緒に設定すること
	bool onGround_ = false;
	bool isActive_ = true;
	bool isAlive_ = true;

	bool isAttack_ = false;

	// ライフサイクル（HP の増減とは別に、死亡演出へ移ったかを持つ）
	EnemyLifeState lifeState_ = EnemyLifeState::Alive;

	// 撃破スコアを二重加算しないためのガード（OnDeathは演出中に複数回呼ばれ得る）
	bool killScored_ = false;
	// 死亡音も同じ理由で1回だけ（killScored_ とは別に持つ。撃破扱いにならない死に方もあるため）
	bool deathSoundPlayed_ = false;

	DamageInfo pendingDamageInfo_;

	std::unique_ptr<HitStop> hitStop_;

	// 被弾時に体を白く光らせるコンポーネント（EmissiveTintを使う）
	std::unique_ptr<HitFlashComponent> hitFlash_;

	bool hasMovementBounds_ = false;
	MovementBounds movementBounds_{};

	// 外部からの行動制御（トレーニングルーム用。通常のプレイでは全部 false のまま）
	bool deathSuppressed_ = false;
	bool attackSuppressed_ = false;
	bool actionSuppressed_ = false;

	// 被弾の記録（表示用）
	uint32_t damageHitCount_ = 0;
	float totalDamageTaken_ = 0.0f;
	float lastDamageTaken_ = 0.0f;

private:
	// 体のモデルの回転を組み立てる
	void ApplyModelRotation();

	// 体のモデルの足元を地面に合わせる
	void ApplyModelGroundOffset();

	Quaternion modelRotationOffset_ = Identity(); // モデル固有の向き補正（差し替えても変わらない）
	Quaternion modelReactionRotation_ = Identity(); // 被弾リアクション（毎フレーム変わる）
	float modelGroundOffset_ = 0.0f; // モデル固有の縦補正（原点が足元でないモデル用）
	float deathModelSink_ = 0.0f; // 死亡モーション中に沈める量
	float deathSinkTimer_ = 0.0f; // 死亡演出に入ってからの経過時間

	// ステートと演出フェーズから再生クリップを決めて流す。毎フレーム呼ぶ
	void UpdateAnimation();

	struct StateClip {
		std::string clip;
		bool loop = true;
		float impactRatio = 0.5f; // 攻撃クリップのみ使用。振り切る瞬間の位置（0〜1）
	};

	// 攻撃時の再生速度の上下限。極端に短い攻撃で倍率が跳ね上がって残像になるのを防ぐ
	static constexpr float kAttackSpeedMin = 0.5f;
	static constexpr float kAttackSpeedMax = 3.0f;
	// 死亡クリップの再生速度の下限
	static constexpr float kDeathClipSpeedMin = 0.6f;
	// とどめの吹き飛びの下限[m/s]。攻撃側の吹き飛ばしが 0 でも倒れたことが分かるようにする
	static constexpr float kDeathLaunchMinSpeed = 5.0f;
	static constexpr float kDeathLaunchMinUpSpeed = 3.5f;

	// 死亡待ちの上限の秒数
	static constexpr float kPendingDeathTimeout = 4.0f;
	// 死亡待ちに入ったときのプレイヤーのコンボ番号
	uint32_t pendingComboId_ = 0;
	// 最後に当たってからの経過時間[秒]
	float pendingDeathTimer_ = 0.0f;
	// 死亡演出に入るときの吹き飛び（とどめの一撃の向きと強さ）
	Vector3 deathLaunchDirection_{};
	KnockbackData deathLaunch_{};
	// とどめの一撃でまだ吹き飛んでいない（のけぞりだけだった）なら、死亡演出の頭で飛ばす
	bool deathLaunchNeeded_ = true;

	// 死亡待ちを進める
	void UpdatePendingDeath(float deltaTime);
	// プレイヤーのコンボが（死亡待ちに入ったときのものから）終わったか
	bool IsComboFinishedForPendingDeath() const;
	std::unordered_map<std::string, StateClip> stateClips_;
	StateClip spawnClip_;
	StateClip deathClip_;
	// 現在のステート名。currentState_ はポインタなので名前は ChangeState で控えておく
	std::string currentStateName_;
	// >0 のとき、攻撃クリップをこの秒数に収まる速度で再生する
	float attackFitSeconds_ = 0.0f;
	// >0 のとき、この速度で攻撃クリップを流す
	float attackSpeedOverride_ = 0.0f;
	// 攻撃の振り始めから終わりまで true。プレイヤーへ向き直らず、予兆を出した向きのまま攻撃する
	bool facingLocked_ = false;
	// 向き直りの速さの上限[度/秒]（0 以下なら即座に向く）と、その一時的な上書き
	float faceTurnSpeed_ = 0.0f;
	float faceTurnSpeedOverride_ = 0.0f;
	// 最後に向けた向き
	Vector3 faceDir_{};

	// ローカル +Z を away（水平方向）へ向ける。速さの上限があれば、今の向きから少しずつ回す
	void TurnToward(const Vector3& away, float deltaTime);
	// 次の UpdateAnimation で攻撃クリップを頭から出し直すか（連続攻撃で振り直すため）
	bool attackAnimRestart_ = false;

	// 現在位置を移動範囲内に押し戻す(位置を動かした直後に呼ぶこと)
	void ClampToMovementBounds();

	// Groundコライダーとのめり込みを解消する（OnCollisionEnter/Stay共通処理）
	void ResolveGroundCollision(BaseCollider* other);

	// 真下の地面まで即座に降ろす
	void SnapToGround();

	// 自分に付いているコライダーの判定をまとめて切り替える（出現前は切っておく）
	void SetCollidersActive(bool active);
};
