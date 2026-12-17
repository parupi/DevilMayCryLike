#pragma once
#include <Math/Vector3.h>
#include <Math/Vector4.h>
#include <memory>
#include <random>
#include <string>
#include "GameObject/Character/CharacterStructs.h"

class Player;
class PlayerStateAttack;
class WeaponTrail;
class RadialBlurEffect;
class SpeedLineEffect;
class BaseRenderer;

/// <summary>
/// プレイヤーの剣攻撃の演出(攻撃の段階を毎フレーム読んで出す)
/// </summary>
class PlayerAttackEffect {
public:
	/// <summary>使うVFXを読み込む（未登録のものだけ）</summary>
	static void LoadVfx();

	/// <summary>Auto のときに攻撃の性能から見た目の種類を決める</summary>
	static AttackVfxStyle ResolveStyle(const std::string& attackName, const AttackData& data);

	PlayerAttackEffect();
	~PlayerAttackEffect();

	void Initialize(Player* player);

	/// <summary>
	/// 更新処理(プレイヤーと武器のワールド行列が更新された後に呼ぶこと)
	/// </summary>
	/// <param name="deltaTime">ヒットストップを反映した時間</param>
	void Update(float deltaTime);

	/// <summary>軌跡を描く</summary>
	void Draw();

	/// <summary>軌跡・光・画面効果を即座に消す</summary>
	void Stop();

	/// <summary>刃先の速度[m/s]</summary>
	const Vector3& GetTipVelocity() const { return tipVelocity_; }
	/// <summary>今の攻撃の見た目の種類（攻撃中でなければ直前の攻撃のもの）</summary>
	AttackVfxStyle GetCurrentStyle() const { return style_; }

private:
	/// <summary>攻撃の段階</summary>
	enum class Stage {None, Startup, Charge, Active, After};

	/// <summary>見た目の種類ごとの色・強さ・長さ</summary>
	struct StyleProfile {
		Vector4 outerColor; // 太い帯の色
		Vector4 coreColor; // 刃先の細い帯の色（白寄り）
		Vector3 glowColor; // 刀身の発光の色
		float glowPeak; // 振り始めの刀身の発光の強さ
		float glowFadeRate; // 振り終わってから光が抜ける速さ（大きいほど早い）
		float trailLifetime; // 太い帯が残る時間
		float smearLifetime; // 刃のブレが残る時間（強攻撃ほど長い）
		const char* moteVfx; // 刀身に集まる光の粒
		float swingSparkCount;// 初速の火花の量
	};
	static const StyleProfile& GetProfile(AttackVfxStyle style);

	void UpdateBladePose(float deltaTime);
	void OnAttackBegin(const PlayerStateAttack& attack);
	void UpdateStartup(const PlayerStateAttack& attack, float deltaTime);
	void UpdateCharge(const PlayerStateAttack& attack, float deltaTime);
	// 溜め中のオーラ（体のまわりから昇る光と、追従ライトの色）
	void UpdateChargeAura(float deltaTime);
	// オーラで変えた追従ライトを元に戻す（変えていなければ何もしない）
	void StopChargeAuraLight();
	void OnSwingBegin();
	void UpdateSwing(const PlayerStateAttack& attack, float deltaTime);
	void PlaySlamImpact();
	void UpdateGlow(float deltaTime);
	void UpdateScreenEffects(float realDeltaTime);

	void ApplyProfile();
	void EmitMote(float countScale);
	void PlayRadialBlur(const Vector3& worldCenter, float strength, float duration);
	void AddCameraShake(float trauma) const;
	void AddCameraFovPunch(float add) const;

	Vector3 RandomOnBlade();
	Vector3 GetFeet() const;
	Vector3 GetChest() const;
	Vector3 GetForward() const;

	Player* player_ = nullptr;
	BaseRenderer* bladeRenderer_ = nullptr;

	// 軌跡: 太い色の帯（刃全体）／刃先の細い白い帯／刃のブレ（モーションブラーの代わり）
	std::unique_ptr<WeaponTrail> mainTrail_;
	std::unique_ptr<WeaponTrail> coreTrail_;
	std::unique_ptr<WeaponTrail> smearTrail_;

	// 画面効果（シーンをまたいで残るので、使い終わったら必ず切る）
	RadialBlurEffect* radialBlur_ = nullptr;
	SpeedLineEffect* speedLine_ = nullptr;

	// 攻撃の状態
	std::string attackName_;
	AttackVfxStyle style_ = AttackVfxStyle::Slash;
	const StyleProfile* profile_ = nullptr;
	Stage prevStage_ = Stage::None;
	float chargeRatio_ = 0.0f;
	bool chargeFull_ = false;
	bool slamImpactDone_ = false;
	// 今の攻撃が急降下（空中の叩きつけ）か
	bool isDive_ = false;
	// 溜めのオーラを次に出すまでの時間
	float auraTimer_ = 0.0f;
	// 溜めのオーラで追従ライトの色・明るさを変えているか
	bool auraLightActive_ = false;
	float moteTimer_ = 0.0f;
	float thrustTimer_ = 0.0f;
	float pulseTime_ = 0.0f;

	// 刃
	Vector3 bladeTip_{};
	Vector3 bladeBase_{};
	Vector3 prevTip_{};
	Vector3 tipVelocity_{};
	bool hasPrevTip_ = false;

	// 刀身の発光
	float glow_ = 0.0f;
	float glowTarget_ = 0.0f;

	// 画面効果の再生状態（実時間で減衰させる）
	float blurTimer_ = 0.0f;
	float blurDuration_ = 0.0f;
	float blurStrength_ = 0.0f;
	float speedLineTimer_ = 0.0f;
	float speedLineDuration_ = 0.0f;
	float speedLineStrength_ = 0.0f;

	std::mt19937 rng_;
};
