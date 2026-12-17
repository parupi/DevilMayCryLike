#pragma once
#include "GameObject/Effect/HitStop.h"
#include <Math/Vector2.h>
#include <cstddef>

class RadialBlurEffect;
class ChromaticAberrationEffect;
class HitFlashEffect;

/// <summary>
/// 攻撃がヒットした瞬間のポストエフェクト
/// </summary>
class HitPostEffect {
public:
	void Initialize();

	/// <param name="deltaTime">実時間を渡すこと(スケール済みだと時間停止中に固まる)</param>
	void Update(float deltaTime);

	/// <param name="screenUV">ヒット位置のスクリーンUV</param>
	void Play(HitStopStrength strength, const Vector2& screenUV);

#ifdef _DEBUG
	// エディタ用
	bool IsPlaying() const { return isPlaying_; }
	RadialBlurEffect* GetRadialBlur() const { return radialBlur_; }
	ChromaticAberrationEffect* GetChroma() const { return chroma_; }
	HitFlashEffect* GetFlash() const { return flash_; }
#endif // _DEBUG

	void Stop();

private:
	// 強さごとの演出量
	struct Preset {
		float duration; // 演出の長さ[秒]
		float blurStrength; // 放射状ブラーの伸び
		float chromaStrength; // 色収差のずらし量
		float flashIntensity; // フラッシュの強さ
	};
	static const Preset kPresets[static_cast<size_t>(HitStopStrength::Count)];

	// 光の色（わずかに暖色にして金属の火花っぽく見せる）
	static constexpr float kFlashColorR = 1.0f;
	static constexpr float kFlashColorG = 0.95f;
	static constexpr float kFlashColorB = 0.85f;

	// eased: 1.0(ヒット直後) → 0.0(終了) の減衰値
	void Apply(float eased);

	RadialBlurEffect* radialBlur_ = nullptr;
	ChromaticAberrationEffect* chroma_ = nullptr;
	HitFlashEffect* flash_ = nullptr;

	Vector2 center_{0.5f, 0.5f};
	Preset current_{};
	float timer_ = 0.0f;
	bool isPlaying_ = false;
};
