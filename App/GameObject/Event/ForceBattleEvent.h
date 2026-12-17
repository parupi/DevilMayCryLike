#pragma once
#include "BaseEvent.h"
#include "Effect/BattleAreaWallEffect.h"
#include <GameObject/Character/Enemy/Enemy.h>
#include <Math/Vector3.h>
#include <vector>

class Player;

/// <summary>
/// 強制戦闘イベント(エリア兼トリガーとして BOX コライダーが必須)
/// </summary>
class ForceBattleEvent : public BaseEvent {
public:
	ForceBattleEvent(std::string objectName);
	virtual ~ForceBattleEvent() override = default;

	void Initialize() override;
	void Update(float deltaTime) override;

	/// <summary>イベント発動：敵の出現＋プレイヤーの閉じ込め</summary>
	void Execute() override;

	/// <summary>プレイヤー進入で発動する（トリガー）</summary>
	void OnCollisionEnter([[maybe_unused]] BaseCollider* other) override;

	/// <summary>出現＆撃破監視の対象となる敵を追加</summary>
	void AddEnemy(Enemy* enemy);

private:
	/// <summary>全滅時にプレイヤーの移動制限を解除する</summary>
	void EndBattle();

	/// <summary>全ての対象敵が撃破されたか</summary>
	bool AreAllEnemiesDefeated() const;

	/// <summary>
	/// コライダーからエリア範囲を取得する
	/// </summary>
	bool TryGetAreaBounds(MovementBounds& outBounds);

	// 敵の移動範囲をエリア境界からどれだけ内側に寄せるか(m)
	static constexpr float kEnemyBoundsMargin = 1.0f;

	// 戦闘中にエリアの範囲を格子状の光の壁で見せる演出
	BattleAreaWallEffect areaWall_;

	// 敵は死亡後に削除されるので、名前で持って毎回引く
	std::vector<std::string> enemyNames_;
	Player* player_ = nullptr;

	bool isBattleActive_ = false;
	bool isFinished_ = false;

	int skipFrames_ = 30;
	int currentFrame_ = 0;
};
