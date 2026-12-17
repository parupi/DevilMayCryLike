#pragma once
#include <string>
#include <Math/Vector3.h>
#include "GameObject/Character/CharacterStructs.h"
#include "EnemyAttackAim.h"

class Enemy;
class EnemyHitbox;

/// <summary>
/// 体そのもので殴る攻撃のパラメータ
/// </summary>
struct BoneAttackParams {
	std::string jointName = "Head"; // 判定を付けるジョイント

	// 判定を体の正面基準で出す(jointName は無視される)
	bool orientToBody = false;

	// 判定の大きさ・オフセット(スケール1のときのワールド単位)
	Vector3 halfExtents{0.5f, 0.5f, 0.5f}; // 判定の大きさ
	Vector3 offset{}; // ジョイント基準のオフセット
	DamageInfo damage; // この攻撃のダメージ・リアクション

	float duration = 1.0f; // 攻撃全体の長さ[s]（クリップ長に合わせる）
	float rushSpeed = 0.0f; // > 0 なら判定が出ている間、正面へまっすぐ突進

	// アニメーションイベントが無いクリップ用のフォールバック
	float hitStartRatio = 0.45f;
	float hitEndRatio = 0.70f;

	// イベントより下の比率を優先するか
	bool preferEvents = true;

	// 予備動作を何秒ぶん引き伸ばすか
	// 伸ばすなら hitStartRatio を hit_start の位置に合わせておくこと
	float extraWindupTime = 0.0f;

	// 予備動作の間、プレイヤーへ向き直る速さの上限[度/秒]
	float windupTurnSpeed = 0.0f;

	// 地面に出す予兆(スケール1基準)
	AttackTelegraphParams telegraph;

	// 攻撃の音(null なら鳴らさない)
	const char* windupSound = nullptr; // 溜めに入った瞬間
	const char* strikeSound = nullptr; // 判定が出た瞬間
	float soundVolume = 0.9f;
};

/// <summary>
/// ボーン追従のヒットボックスで殴る攻撃を実行するコンポーネント
/// </summary>
class EnemyBoneAttackComponent {
public:
	// イベントのタグ名。.anim.json にこの名前で打つ
	static constexpr const char* kHitStartTag = "hit_start";
	static constexpr const char* kHitEndTag = "hit_end";

	explicit EnemyBoneAttackComponent(EnemyHitbox* hitbox);

	void BeginAttack(Enemy& enemy, const BoneAttackParams& params);
	void Update(Enemy& enemy, float deltaTime);

	/// <summary>
	/// 攻撃を中断して判定を消す(必ずステートの Exit() から呼ぶこと)
	/// </summary>
	void Cancel(Enemy& enemy);

	bool IsFinished() const { return finished_; }
	/// <summary>判定が出ている最中か（ブレスの炎を吹き続ける等、本編の演出に使う）</summary>
	bool IsHitActive() const { return hitActive_; }
	/// <summary>判定が出る前の予備動作中か（チャージ演出の判定に使う）</summary>
	bool IsWindingUp() const;
	/// <summary>
	/// 予備動作の進み具合
	/// </summary>
	float GetWindupProgress() const;
	/// <summary>
	/// 予兆マーカーの進み具合
	/// </summary>
	float GetTelegraphProgress() const;

private:
	void SetHitActive(Enemy& enemy, bool active);
	// 本編（判定が出てから終わるまで）のクリップ再生速度を決める
	void ApplyStrikeAnimSpeed(Enemy& enemy);
	// 予兆マーカーを敵の足元へ出し直す。狙いを固定したら呼ぶのをやめて自動で畳ませる
	void UpdateTelegraph(Enemy& enemy);

	EnemyHitbox* hitbox_;
	BoneAttackParams params_;
	// 予兆と、判定が出た瞬間に固定する狙い（体の向き・突進の進路）
	EnemyAttackAim aim_;
	float timer_ = 0.0f;
	bool finished_ = true;
	bool hitActive_ = false;
	// このクリップがイベントを持っているか。持たない場合だけ比率で代用する
	bool useEvents_ = false;

	// 予備動作（溜め）
	bool inWindup_ = false;
	float windupTimer_ = 0.0f; // 溜めの経過[s]
	float windupDuration_ = 0.0f; // 溜めの実時間[s]
	float windupClipSeconds_ = 0.0f; // クリップ側の溜めの長さ[s]。本編はここから始まる

	// 判定を出したいかどうか
	bool hitRequested_ = false;
};
