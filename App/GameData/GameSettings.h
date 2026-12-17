#pragma once
#include <cstdint>

/// <summary>
/// プレイに関わる設定値
/// </summary>
class GameSettings {
public:
	// カメラ感度の倍率。1.0 が GameCamera の既定値そのまま
	static constexpr float kMinSensitivity = 0.2f;
	static constexpr float kMaxSensitivity = 2.0f;
	/// <summary>OPTION で左右キー1回ぶんの変化量</summary>
	static constexpr float kSensitivityStep = 0.1f;

	static GameSettings& GetInstance();

	/// <summary>保存済みの設定を読み込む</summary>
	void Initialize();

	/// <summary>今の値をファイルへ書き出す</summary>
	void Save();

	/// <summary>右スティックの感度倍率</summary>
	float GetCameraSensitivity() const { return cameraSensitivity_; }
	void SetCameraSensitivity(float scale);

	/// <summary>カメラの上下を反転するか</summary>
	bool IsInvertCameraY() const { return invertCameraY_; }
	void SetInvertCameraY(bool invert);

	/// <summary>ゲーム開始時にチュートリアルを流すか</summary>
	bool IsTutorialEnabled() const { return tutorialEnabled_; }
	void SetTutorialEnabled(bool enabled);

	/// <summary>
	/// アクションガイドをいつ出すか(ActionGuideMode と同じ並び)
	/// </summary>
	static constexpr int32_t kActionGuideModeCount = 3;

	/// <summary>コントローラーの振動の強さ 0〜1（0 で振動しない）</summary>
	float GetVibration() const { return vibration_; }
	void SetVibration(float scale);
	static constexpr float kVibrationStep = 0.1f;
	int32_t GetActionGuideMode() const { return actionGuideMode_; }
	void SetActionGuideMode(int32_t mode);

	/// <summary>アンチエイリアス（FXAA）を掛けるか</summary>
	bool IsAntiAliasingEnabled() const { return antiAliasing_; }
	void SetAntiAliasingEnabled(bool enabled);
	/// <summary>
	/// 今の値を FXAA のエフェクトへ反映する
	/// </summary>
	void ApplyAntiAliasing() const;

private:
	GameSettings() = default;
	~GameSettings() = default;
	GameSettings(const GameSettings&) = delete;
	GameSettings& operator=(const GameSettings&) = delete;

	// GlobalVariables 側の値をメンバへ取り込む
	void PullValues();

	float cameraSensitivity_ = 1.0f;
	bool invertCameraY_ = false;
	bool tutorialEnabled_ = true;
	int32_t actionGuideMode_ = 2;
	float vibration_ = 1.0f;
	bool antiAliasing_ = true;

	bool isInitialized_ = false;
};
