#pragma once
#include "ActionGuideTypes.h"

#include <array>
#include <string>

/// <summary>
/// アクションガイドの調整値
/// AddItem の既定値と json の値は一致させておくこと
/// </summary>
struct ActionGuideSettings {
	static constexpr const char* kDirectoryName = "UI";
	static constexpr const char* kGroupName = "ActionGuide";

	// 中身
	int32_t maxEntries = 5; ///< 最大表示件数
	bool showPreview = true; ///< 少し待つと出る派生を出すか
	bool showLockOn = true; ///< ロックオンを出すか
	bool showJump = true; ///< ジャンプを出すか
	bool showDodge = true; ///< 回避を出すか
	/// <summary>カテゴリごとの優先度(大きいほど上)</summary>
	std::array<int32_t, kActionGuideCategoryCount> priorities{};

	// 表示名（攻撃以外。攻撃の名前は攻撃エディタの Guide Name）
	std::string nameJump = "ジャンプ";
	std::string nameDodge = "回避";
	std::string nameLockOn = "ロックオン";
	// 押し方の言葉
	std::string textHold = "長押し";
	std::string textRelease = "離す";
	std::string textWait = "少し待って";

	// 配置（1280x720 の画面座標）
	float iconX = 1060.0f; ///< アイコンの中心の x
	float bottomY = 680.0f; ///< 一番下の行の中心の y
	float tutorialRoomRaise = 70.0f; ///< チュートリアルの部屋で持ち上げる量
	// 5行ぶん積んでも、スタイルランクの数字（y≈425）に届かない間隔
	float rowSpacing = 34.0f;
	float iconSize = 28.0f;
	float fontSize = 19.0f;
	float gestureFontSize = 15.0f;
	float textGap = 10.0f; ///< アイコンと文字の間
	float backdropAlpha = 0.55f; ///< 行の後ろの帯の濃さ
	float backdropWidth = 300.0f;

	// 見え方
	float normalAlpha = 1.0f;
	float previewAlpha = 0.4f;
	float fadeTime = 0.12f; ///< 入れ替わったときのフェード[秒]
	float fadeStartAlpha = 0.35f; ///< フェードの始まりの濃さ
	float slideOffset = 10.0f; ///< 横すべりの量[px]
	float queuedMarkSize = 8.0f; ///< 先行入力済みの印の大きさ

	/// <summary>保存済みの値を読み込む</summary>
	void RegisterAndLoad();
	/// <summary>今の値を読み直す</summary>
	void Apply();
	/// <summary>ファイルへ書き出す</summary>
	static void Save();

	/// <summary>優先度の項目名を取得</summary>
	static const char* PriorityKey(ActionGuideCategory category);
	/// <summary>カテゴリのエディタ表示名</summary>
	static const char* CategoryLabel(ActionGuideCategory category);
	/// <summary>カテゴリごとの優先度の既定値</summary>
	static int32_t DefaultPriority(ActionGuideCategory category);

	static constexpr int32_t kMaxRows = 8;
};
