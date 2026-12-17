#pragma once
#include <string>
#include <memory>

class Enemy;

class EnemyStateBase {
public:
	virtual ~EnemyStateBase() = default;
	virtual void Enter(Enemy& enemy) { enemy; }
	virtual void Update(Enemy& enemy, float deltaTime) = 0;
	virtual void Exit(Enemy& enemy) { enemy; }

	/// <summary>
	/// 被弾・落下への反応を再生しているステートか(true なら棒立ちモードでも最後まで再生する)
	/// </summary>
	virtual bool IsReaction() const { return false; }
};