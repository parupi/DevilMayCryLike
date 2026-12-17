#pragma once

/// <summary>
/// チュートリアルの部屋で START の押し方を見分ける
/// </summary>
class TutorialSkipInput {
public:
	enum class Result {
		None, ///< 何も起きていない（押している途中も含む）
		Pause, ///< 短く押して離した。ポーズを開く
		Skip, ///< スキップする
	};

	/// <summary>
	/// 更新処理
	/// </summary>
	Result Update(float deltaTime, bool enabled = true);

	/// <summary>
	/// 押しっぱなしのボタンを数えないようにする(操作に戻るたびに呼ぶ)
	/// </summary>
	void Reset();

	/// <summary>ゲージの進み具合 [0, 1]</summary>
	float GetProgress() const { return progress_; }

	/// <summary>今押し続けているか（ゲージを出すかの判断に使う）</summary>
	bool IsHolding() const { return holding_; }

	/// <summary>今の押下が始まってからの時間[s]</summary>
	float GetHoldTime() const { return holdTime_; }

	/// <summary>
	/// ゲージを出すか
	/// </summary>
	bool IsGaugeVisible() const { return skipped_ || (holding_ && holdTime_ >= kShowDelay); }

	/// <summary>スキップが決まったか</summary>
	bool IsSkipped() const { return skipped_; }

	/// <summary>スキップに必要な長押しの時間[s]</summary>
	static constexpr float kHoldDuration = 1.5f;
	/// <summary>この時間より短く押して離したらポーズ扱い</summary>
	static constexpr float kTapMaxDuration = 0.3f;
	/// <summary>押し始めてからゲージを出すまで[s]</summary>
	static constexpr float kShowDelay = 0.12f;
	/// <summary>離したあとゲージが減る速さ[1/s]</summary>
	static constexpr float kDrainSpeed = 2.5f;

private:
	/// <summary>START か M が押されているか</summary>
	static bool IsPressed();

	float progress_ = 0.0f;
	float holdTime_ = 0.0f;
	bool holding_ = false;
	bool skipped_ = false;
	/// <summary>前のフレームで押されていたか</summary>
	bool prevPressed_ = true;
	/// <summary>押しっぱなしのボタンを数えない</summary>
	bool waitRelease_ = true;
};
