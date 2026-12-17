#pragma once
#include "Math/Vector3.h"

class AnimationPlayer;

/// <summary>
/// 足音を鳴らすタイミングを決めるクラス(プレイヤーと骸骨で共用)
/// クリップに footstep イベントがあればそれを使い、無ければ歩いた距離で刻む
/// </summary>
class FootstepTracker {
public:
	/// <summary>1歩ぶんの距離[m]</summary>
	void SetStrideLength(float meters) { strideLength_ = (meters > 0.01f) ? meters : 0.01f; }

	/// <summary>
	/// 更新処理(足が着いたフレームだけ true を返す)
	/// </summary>
	/// <param name="worldPosition">今の位置</param>
	/// <param name="grounded">接地しているか</param>
	/// <param name="animation">null 可</param>
	bool Update(const Vector3& worldPosition, bool grounded, const AnimationPlayer* animation);

	/// <summary>
	/// 今の1歩が右足か
	/// </summary>
	bool IsRightFoot() const { return (stepCount_ % 2) == 1; }

	/// <summary>位置が飛んだとき（ワープ・リスポーン）に呼ぶ</summary>
	void Reset();

private:
	float strideLength_ = 1.9f;
	float travelled_ = 0.0f;
	int stepCount_ = 0;
	Vector3 previousPosition_{};
	bool hasPrevious_ = false;
};
