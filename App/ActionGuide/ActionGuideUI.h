#pragma once
#include "ActionGuideTypes.h"

#include <array>
#include <string>

class Sprite;
class TextLabel;
struct ActionGuideSettings;

/// <summary>
/// アクションガイドを画面右下に描く
/// スプライトは生成順に描かれるので、ポーズの暗幕より先に作ること
/// </summary>
class ActionGuideUI {
public:
	void Initialize();

	/// <summary>
	/// 更新処理
	/// </summary>
	/// <param name="viewModel">描く内容</param>
	/// <param name="allowed">操作中か</param>
	/// <param name="raise">一番下の行を持ち上げる量</param>
	/// <param name="deltaTime">実時間[秒]</param>
	void Update(const ActionGuideViewModel& viewModel, const ActionGuideSettings& settings, bool allowed, float raise, float deltaTime);

private:
	struct Row {
		Sprite* strip = nullptr; ///< 後ろの帯
		Sprite* dot = nullptr; ///< 先行入力済みの印
		Sprite* circle = nullptr; ///< 丸いアイコン
		Sprite* capLeft = nullptr; ///< 横長アイコンの左端
		Sprite* middle = nullptr; ///< 横長アイコンの中
		Sprite* capRight = nullptr; ///< 横長アイコンの右端
		TextLabel* iconText = nullptr;
		TextLabel* prefix = nullptr;
		TextLabel* gesture = nullptr;
		TextLabel* name = nullptr;

		ActionGuideEntry entry; ///< いま出している内容
		bool hasEntry = false; ///< 中身があるか
		float presence = 0.0f; ///< 出ている度合い 0〜1
	};

	void ApplyRow(Row& row, int32_t index, const ActionGuideSettings& settings, float raise, bool usePad);
	void HideRow(Row& row);

	std::array<Row, 8> rows_{};
	/// <summary>ガイド全体の濃さ</summary>
	float guideAlpha_ = 0.0f;
	bool allowed_ = false;
};
