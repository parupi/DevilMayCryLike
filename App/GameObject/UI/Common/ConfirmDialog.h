#pragma once
#include <Graphics/Rendering/Sprite/Sprite.h>
#include <Graphics/Text/TextLabel.h>
#include <string>

class MenuNavigator;

/// <summary>
/// 確認ダイアログ(開いたときの選択は必ず NO 側から始まる)
/// </summary>
class ConfirmDialog {
public:
	enum class Answer {
		None, ///< まだ決まっていない
		Yes,
		No,
	};

	/// <param name="idPrefix">スプライト名の重複を避けるための接頭辞</param>
	void Initialize(const std::string& idPrefix, SpriteLayer layer);

	/// <summary>問いかけの文言を指定して開く</summary>
	void Open(const std::string& message);
	/// <summary>閉じる。YES のあとも出したままにしたい場合は呼ばない</summary>
	void Close();

	/// <summary>
	/// 更新処理(決まったフレームだけ Yes / No を返す)
	/// </summary>
	Answer Update(const MenuNavigator& navigator);

	/// <summary>開いているか（フェード中は含まない）</summary>
	bool IsOpen() const { return isOpen_; }
	/// <summary>まだ画面に映っているか</summary>
	bool IsVisible() const { return alpha_ > 0.0f; }

private:
	Sprite* backdrop_ = nullptr;
	TextLabel* message_ = nullptr;
	TextLabel* yes_ = nullptr;
	TextLabel* no_ = nullptr;

	bool isOpen_ = false;
	/// <summary>0 = YES / 1 = NO</summary>
	int32_t selectedIndex_ = 1;
	float alpha_ = 0.0f;

	static constexpr float kFadeTime = 0.18f;
	static constexpr float kBackdropAlpha = 0.85f;
	static constexpr float kDimBrightness = 0.45f;
	static constexpr float kMessageY = 320.0f;
	static constexpr float kAnswerY = 420.0f;
	static constexpr float kAnswerOffsetX = 110.0f;
};
