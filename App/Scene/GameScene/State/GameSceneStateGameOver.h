#pragma once
#include "Scene/GameScene/State/GameSceneStateBase.h"

/// <summary>
/// 死亡後の状態
/// </summary>
class GameSceneStateGameOver : public GameSceneStateBase {
public:
	GameSceneStateGameOver() = default;
	~GameSceneStateGameOver() = default;

	void Enter(GameScene& scene) override;
	void Update(GameScene& scene) override;
	void Exit(GameScene& scene) override;

private:
	/// <summary>シーンの切り替えを要求済みか</summary>
	bool requested_ = false;
};
