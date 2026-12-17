#pragma once
#include "Scene/GameScene/State/GameSceneStateBase.h"

/// <summary>
/// トレーニングルームの設定メニューを開いている状態
/// </summary>
class GameSceneStateTrainingMenu : public GameSceneStateBase {
public:
	GameSceneStateTrainingMenu() = default;
	~GameSceneStateTrainingMenu() = default;

	void Enter(GameScene& scene) override;
	void Update(GameScene& scene) override;
	void Exit(GameScene& scene) override;
};
