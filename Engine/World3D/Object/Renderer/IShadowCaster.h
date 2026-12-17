#pragma once
#include "Math/Vector3.h"

class IShadowCaster {
public:
	virtual void DrawShadow() = 0;
	virtual ~IShadowCaster() = default;

	/// <summary>
	/// カリング用の境界球(false なら常に描く)
	/// </summary>
	virtual bool GetShadowBoundingSphere([[maybe_unused]] Vector3& outCenter, [[maybe_unused]] float& outRadius) const { return false; }

	/// <summary>
	/// 影をまとめて描く側へ回せたら true
	/// </summary>
	virtual bool SubmitShadowInstanced() { return false; }
};
