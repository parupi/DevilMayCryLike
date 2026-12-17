#pragma once
#include "Math/Vector3.h"

class IDeferredDrawable {
public:
	virtual void DrawGBuffer() = 0;
	/// <summary>
	/// 視錐台カリング用の境界球(false なら常に描く)
	/// </summary>
	virtual bool GetCullingSphere([[maybe_unused]] Vector3& outCenter, [[maybe_unused]] float& outRadius) const { return false; }
	/// <summary>
	/// まとめて描く側へ回せたら true
	/// </summary>
	virtual bool SubmitInstanced() { return false; }
	virtual ~IDeferredDrawable() = default;
};
