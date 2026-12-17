#pragma once
#include "Math/Vector3.h"
#include "GameObject/Character/CharacterStructs.h"

/// <summary>
/// 攻撃が当たったときのダメージ・方向・耐性・ノックバック性能をまとめて解決する
/// </summary>
namespace CombatHit {

	/// <summary>攻撃を出した側の情報</summary>
	struct Attacker {
		Vector3 position{}; // ワールド座標
		Vector3 forward{}; // 水平な正面
	};

	/// <summary>ヒットの解決結果</summary>
	struct Result {
		/// <summary>受け取る側へ渡す情報</summary>
		DamageInfo info{};
		/// <summary>
		/// 被弾リアクションへ入ってよいか
		/// </summary>
		bool causesReaction = true;
	};

	/// <summary>
	/// ノックバックの向きを決める
	/// </summary>
	Vector3 ResolveDirection(const KnockbackData& knockback, const Attacker& attacker, const Vector3& targetPosition);

	/// <summary>
	/// ReactionType ごとの補正を掛ける
	/// </summary>
	KnockbackData ApplyTypeScale(KnockbackData knockback);

	/// <summary>
	/// 敵の耐性を適用する
	/// </summary>
	KnockbackData ApplyResistance(KnockbackData knockback, const KnockbackResistance& resistance);

	/// <summary>
	/// プレイヤーの攻撃データから、敵へ渡すヒット情報を作る
	/// </summary>
	Result Resolve(const AttackData& attack, const Attacker& attacker, const Vector3& targetPosition, const KnockbackResistance& resistance);

	/// <summary>
	/// KnockbackData が埋まっている情報を解決する
	/// </summary>
	Result Resolve(const DamageInfo& rawInfo, const Attacker& attacker, const Vector3& targetPosition, const KnockbackResistance& resistance);

}
