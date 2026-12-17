#pragma once
#include "BaseOffScreen.h"

/// <summary>
/// アンチエイリアス(AddEffect だと後から足す演出に追い越されるので SetFinalEffect で入れる)
/// </summary>
class FxaaEffect : public BaseOffScreen {
public:
	// HLSL の FxaaParam と並びを合わせること（FXAA.PS.hlsl）
	struct FxaaData {
		float rcpFrameX = 0.0f;
		float rcpFrameY = 0.0f;
		float subpix = 0.75f;
		// 暗い床・壁の縁を拾うため高品質寄りの値にしてある
		float edgeThreshold = 0.125f;
		float edgeThresholdMin = 0.0312f;
		float showEdges = 0.0f;
		float _pad0 = 0.0f;
		float _pad1 = 0.0f;
	};

	explicit FxaaEffect(const std::string& name);
	~FxaaEffect();

	void Update() override;
	void Draw() override;

	FxaaData& GetEffectData() { return *effectDataPtr_; }

private:
	uint32_t effectHandle_ = 0;
	FxaaData* effectDataPtr_ = nullptr;
};
