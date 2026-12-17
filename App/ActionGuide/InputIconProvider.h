#pragma once
#include "ActionGuideTypes.h"

#include <Math/Vector4.h>
#include <string>

struct ActionGuideSettings;

/// <summary>アイコンの形</summary>
enum class InputIconShape : uint8_t {
	Circle, ///< 丸
	Wide, ///< 横長の角丸
};

/// <summary>1つのアイコンの見た目</summary>
struct InputIcon {
	InputIconShape shape = InputIconShape::Circle;
	Vector4 fillColor = {1.0f, 1.0f, 1.0f, 1.0f};
	Vector4 textColor = {0.0f, 0.0f, 0.0f, 1.0f};
	std::string text;
	/// <summary>横幅の倍率</summary>
	float widthScale = 1.0f;
};

/// <summary>
/// 論理入力から、今の入力デバイスに合うアイコンと文字を決める
/// </summary>
class InputIconProvider {
public:
	/// <summary>今パッドの表記で出すか</summary>
	static bool UsePad();

	/// <summary>入力のアイコン</summary>
	static InputIcon Resolve(InputAction action, bool usePad);

	/// <summary>アイコンの左に出す組み合わせの文字を取得</summary>
	static std::string PrefixText(const InputBinding& binding, bool usePad);

	/// <summary>押し方の文字を取得</summary>
	static std::string GestureText(const InputBinding& binding, const ActionGuideSettings& settings);
};
