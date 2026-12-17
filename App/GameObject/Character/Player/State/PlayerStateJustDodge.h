#pragma once
#include "PlayerStateBase.h"

/// <summary>
/// ジャスト回避ステート
/// </summary>
class PlayerStateJustDodge : public PlayerStateBase {
public:
	void Enter(Player& player) override;
	void Update(Player& player, float deltaTime) override;
	void Exit(Player& player) override;
	void ExecuteCommand(Player& player, const PlayerCommand& command) override;
	const char* GetDebugName() const override { return "JustDodge"; }
};
