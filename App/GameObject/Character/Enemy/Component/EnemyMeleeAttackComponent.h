#pragma once
#include <Math/Vector3.h>
#include <vector>
#include "EnemyAttackAim.h"

class Enemy;
class Object3d;

struct MeleeAttackParams {
	float windupDuration = 0.5f; // 予備動作: 構えポーズを保持する時間
	float attackDuration = 0.25f; // 攻撃モーションの時間
	float rushSpeed = 0.0f; // > 0 なら攻撃フェーズ中、正面へまっすぐ突進

	// weaponTranslate[1] と weaponRotate[1] が構えポーズ（t=0）になる
	std::vector<Vector3> weaponTranslate;
	std::vector<Vector3> weaponRotate;

	// 地面に出す予兆(スケール1基準)
	AttackTelegraphParams telegraph;

	// 攻撃の音(null なら鳴らさない)
	const char* windupSound = nullptr; // 構えに入った瞬間
	const char* swingSound = nullptr; // 振り始めた瞬間
	float soundVolume = 0.8f;
};

/// <summary>
/// 近接攻撃実行コンポーネント
/// </summary>
class EnemyMeleeAttackComponent {
public:
	explicit EnemyMeleeAttackComponent(Object3d* weapon);

	void BeginAttack(Enemy& enemy, const MeleeAttackParams& params);
	void Update(Enemy& enemy, float deltaTime);

	/// <summary>
	/// 予兆と向きの固定を後始末する(必ずステートの Exit() から呼ぶこと)
	/// </summary>
	void Cancel(Enemy& enemy);

	bool IsFinished() const { return finished_; }
	bool IsWindingUp() const { return !finished_ && timer_ < params_.windupDuration; }

private:
	void ApplyWeaponPose(float t);

	Object3d* weapon_;
	MeleeAttackParams params_;
	// 予兆と、振り始めに固定する狙い（体の向き・突進の進路）
	EnemyAttackAim aim_;
	float timer_ = 0.0f;
	bool finished_ = true;
	// 振りの音は1回だけ。Attack フェーズは毎フレーム通るので、鳴らしたかを覚えておく
	bool swingSoundPlayed_ = false;
};
