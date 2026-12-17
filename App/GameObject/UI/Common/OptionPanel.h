#pragma once
#include <Graphics/Rendering/Sprite/Sprite.h>
#include <Graphics/Text/TextLabel.h>
#include <array>

class MenuNavigator;

/// <summary>
/// タイトルの OPTION 画面
/// </summary>
class OptionPanel {
public:
	void Initialize();

	/// <summary>表示を始める</summary>
	void Open();
	/// <summary>閉じ始める</summary>
	void Close();

	void Update(const MenuNavigator& navigator);

	/// <summary>まだ画面に映っているか（フェード中を含む）</summary>
	bool IsVisible() const { return state_ != State::Hidden; }

private:
	/// <summary>項目</summary>
	enum class Row {
		MasterVolume,
		BgmVolume,
		SeVolume,
		Sensitivity,
		Vibration,
		InvertY,
		Tutorial,
		ActionGuide,
		AntiAliasing,

		Count,
	};
	static constexpr int32_t kRowCount = static_cast<int32_t>(Row::Count);

	enum class State {
		Hidden,
		Appearing,
		Shown,
		Closing,
	} state_ = State::Hidden;

	/// <summary>1行ぶんの表示要素</summary>
	struct RowSprites {
		TextLabel* label = nullptr;
		TextLabel* value = nullptr; ///< 値の文字
		Sprite* barBack = nullptr;
		Sprite* barFill = nullptr;
	};

	// 左右入力で選択中の行の値を動かす
	void ChangeValue(int32_t direction);
	// 見た目（選択位置・値・アルファ）を今の状態に合わせる
	void Refresh();
	// 数値の行の表示を更新する。ratio はバーの伸び具合、number は表示する数
	void RefreshNumberRow(RowSprites& row, float ratio, int32_t number, float brightness);
	// ON/OFF の行の表示を更新する
	void RefreshToggleRow(RowSprites& row, bool value, float brightness);
	// 選択肢の行の表示を更新する（値を文字で出す）
	void RefreshChoiceRow(RowSprites& row, const char* text, float brightness);

	// 選択肢の行（ON/OFF や OFF/BATTLE/ALWAYS）。バーを使わず、値を文字で出す
	static bool IsToggleRow(Row row) {
		return row == Row::InvertY || row == Row::Tutorial || row == Row::ActionGuide || row == Row::AntiAliasing;
	}

	std::array<RowSprites, kRowCount> rows_{};
	Sprite* backdrop_ = nullptr;
	TextLabel* title_ = nullptr;
	Sprite* highlight_ = nullptr; ///< 選択中の行の後ろに敷く加算グロー
	Sprite* cursor_ = nullptr; ///< 選択中の行を指す矢印
	TextLabel* hint_ = nullptr;

	int32_t selectedIndex_ = 0;
	float alpha_ = 0.0f;
	/// <summary>選択中の行の明滅に使う経過時間</summary>
	float pulseTimer_ = 0.0f;

	// レイアウト
	// 9行が、上のタイトル（y=128）と下の操作案内（y=654）の間に収まる位置と間隔
	static constexpr float kRowStartY = 204.0f;
	static constexpr float kRowSpacing = 48.0f;
	static constexpr float kLabelX = 330.0f;
	static constexpr float kValueX = 700.0f;
	static constexpr float kBarWidth = 240.0f;
	static constexpr float kBarHeight = 6.0f;
	/// <summary>数値の右端</summary>
	static constexpr float kValueRightX = 1010.0f;
	static constexpr float kCursorX = 292.0f;
	static constexpr float kFontSize = 28.0f;

	static constexpr float kFadeTime = 0.22f;
	/// <summary>暗幕の濃さ</summary>
	static constexpr float kBackdropAlpha = 0.94f;
	/// <summary>選ばれていない行の暗さ</summary>
	static constexpr float kDimBrightness = 0.45f;
};
