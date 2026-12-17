#pragma once
#include <Math/Vector3.h>

class LockOnSystem;
class Object3d;

class LockOnTarget {
public:
	// 初期化
	void Initialize(LockOnSystem* system, Object3d* owner);
	// 終了
	void Finalize();

	/// <summary>
	/// システム側が破棄されるときに呼ばれる(LockOnSystem のデストラクタ専用)
	/// </summary>
	void DetachSystem() { system_ = nullptr; }

	/// <summary>
	/// 狙う位置
	/// </summary>
	Vector3 GetWorldPosition() const;

	/// <summary>
	/// 足元の位置
	/// </summary>
	Vector3 GetFootPosition() const;

	bool IsLockable() const;

	// 対象の残りHP割合（0〜1）。敵でなければ1を返す（レティクルのHP表示用）
	float GetHpRatio() const;

	// 対象がノックバック無効（スーパーアーマー）中かどうか。敵でなければfalse（レティクルの色変化用）
	bool IsKnockbackImmune() const;

private:
	LockOnSystem* system_ = nullptr;
	Object3d* owner_ = nullptr;
};

