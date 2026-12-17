#pragma once
#include <string>

class Player;
class InputContext;

/// <summary>
/// 1フレームぶんの判定に使う状態
/// </summary>
struct ActionGuideContext {
	/// <summary>プレイヤーのステート名</summary>
	std::string state;
	/// <summary>攻撃中の攻撃名(攻撃中でなければ空)</summary>
	std::string currentAttack;

	bool isAttacking = false;
	bool isCharging = false;
	bool isGrounded = false;
	bool isLockOn = false;
	bool counterWindowOpen = false;

	bool isStunned = false; ///< ノックバック中
	bool isDead = false; ///< 死亡演出中
	bool isInCutscene = false; ///< カットシーン中
	bool isInputLocked = false; ///< 入力を受け付けていない
	bool isInBattle = false; ///< 戦闘中
};

/// <summary>既存のシステムから ActionGuideContext を作る</summary>
class ActionGuideContextBuilder {
public:
	static ActionGuideContext Build(Player& player, const InputContext* inputContext);
};
