#pragma once
#include <chrono>

/// <summary>
/// フレームレートの上限を掛けるタイマー(既定は上限なしで vsync 任せ)
/// </summary>
class FrameTimer {
public:
	void Initialize();
	/// <summary>上限FPSに達するまで待つ</summary>
	void Update();

	/// <summary>上限FPSを設定する</summary>
	void SetTargetFps(float fps) { targetFps_ = fps; }
	float GetTargetFps() const { return targetFps_; }

private:
	std::chrono::steady_clock::time_point reference_;
	// 上限FPS。0以下で無制限
	float targetFps_ = 0.0f;
};
