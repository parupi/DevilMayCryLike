#pragma once
#include <cstdint>
#include <string>
#include <vector>

/// <summary>
/// アクションガイドで共有する型
/// </summary>

/// <summary>その行動を今どう扱えるか</summary>
enum class ActionAvailability : uint8_t {
	Unavailable, ///< 出せない（表示しない）
	Preview, ///< この先出せるが、今押しても出ない
	Buffered, ///< 今押すと先行入力になる
	Executable, ///< 今押せばすぐ出る
};

/// <summary>論理入力</summary>
enum class InputAction : uint8_t {
	None,
	Attack, ///< 通常攻撃
	StrongAttack, ///< 強攻撃
	Jump, ///< ジャンプ
	Dodge, ///< 回避
	LockOn, ///< ロックオン
};

/// <summary>押し方</summary>
enum class InputGesture : uint8_t {
	Press, ///< 押す
	Hold, ///< 長押し
	Release, ///< 離す（溜め中）
	WaitPress, ///< 少し待ってから押す
};

/// <summary>一緒に入れるスティックの向き</summary>
enum class StickHint : uint8_t {
	None,
	Forward, ///< 前（敵の方）
	Back, ///< 後ろ
};

/// <summary>
/// 1項目の入力の組み合わせ
/// </summary>
struct InputBinding {
	InputAction action = InputAction::None;
	InputGesture gesture = InputGesture::Press;
	StickHint stick = StickHint::None;
	bool withLockOn = false;

	bool operator==(const InputBinding&) const = default;
};

using ActionGuideID = uint32_t;

/// <summary>
/// 候補の種類
/// </summary>
enum class ActionGuideCategory : uint8_t {
	ChargeRelease, ///< 溜め中に離す
	Counter, ///< ジャスト回避直後のカウンター
	ComboBranch, ///< 今の攻撃からの派生
	BranchLater, ///< 少し待つと出る派生
	RootInterrupt, ///< 別のボタンで割り込むルート攻撃
	RootAttack, ///< 攻撃していないときのルート攻撃
	Dodge, ///< 回避
	Jump, ///< ジャンプ
	LockOn, ///< ロックオン

	Count,
};
constexpr int32_t kActionGuideCategoryCount = static_cast<int32_t>(ActionGuideCategory::Count);

/// <summary>表示する1行</summary>
struct ActionGuideEntry {
	ActionGuideID id = 0;
	InputBinding binding;
	std::string displayName;
	ActionAvailability availability = ActionAvailability::Unavailable;
	int32_t priority = 0;
	/// <summary>先行入力として押してあるか</summary>
	bool queued = false;

	bool operator==(const ActionGuideEntry&) const = default;
};

/// <summary>ガイドが描くもの</summary>
struct ActionGuideViewModel {
	std::vector<ActionGuideEntry> entries;
	bool visible = false;

	bool operator==(const ActionGuideViewModel&) const = default;
};
