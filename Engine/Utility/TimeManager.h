#pragma once

/// <summary>
/// ゲーム内の時間を用途ごとに分けて配るクラス
/// </summary>
class TimeManager {
public:
	/// <summary>
	/// 更新処理(RequestGameTimeScale() を呼ぶ処理より前に呼ぶこと)
	/// </summary>
	static void Update();

	/// <summary>
	/// このフレームのゲーム時間スケールを要求する(一番遅いものが採用される)
	/// </summary>
	static void RequestGameTimeScale(float scale);

	/// <summary>このフレームで採用されているゲーム時間スケール</summary>
	static float GetGameTimeScale() { return gameTimeScale_; }
	/// <summary>VFX用の時間スケール（ヒットストップ中も vfxBias 分だけ進む）</summary>
	static float GetVFXTimeScale();

	/// <summary>実時間[秒]</summary>
	static float GetRealDelta() { return realDelta_; }
	/// <summary>ゲーム進行用[秒]</summary>
	static float GetGameDelta() { return realDelta_ * gameTimeScale_; }
	/// <summary>VFX用[秒]</summary>
	static float GetVFXDelta() { return realDelta_ * GetVFXTimeScale(); }
	/// <summary>UI用[秒]</summary>
	static float GetUIDelta() { return realDelta_; }

	/// <summary>
	/// ヒットストップ中にVFXをどれだけ動かすか[0,1]
	/// </summary>
	static void SetVFXBias(float bias);
	static float GetVFXBias() { return vfxBias_; }

private:
	// 実時間の1フレーム経過秒数
	static float realDelta_;
	// このフレームのゲーム時間スケール（Update()で1.0に戻り、Requestで下がる）
	static float gameTimeScale_;
	// ヒットストップ中にVFXを動かす割合
	static float vfxBias_;
};
