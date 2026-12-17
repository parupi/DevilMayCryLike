#pragma once
#include "ActionGuideTypes.h"

#include <string>
#include <unordered_map>

struct ActionGuideSettings;

/// <summary>
/// ガイドの表示定義
/// </summary>
class ActionGuideCatalog {
public:
	// 攻撃以外の行動の ID
	static constexpr ActionGuideID kJump = 1;
	static constexpr ActionGuideID kDodge = 2;
	static constexpr ActionGuideID kLockOn = 3;
	/// <summary>攻撃の ID はここから順に振る</summary>
	static constexpr ActionGuideID kAttackIdBase = 1000;

	/// <summary>攻撃名に対応する ID を取得</summary>
	ActionGuideID GetAttackId(const std::string& attackName);

	/// <summary>表示名を取得</summary>
	std::string GetDisplayName(ActionGuideID id, const ActionGuideSettings& settings) const;

	/// <summary>攻撃をガイドに出してよいか</summary>
	bool IsVisibleInGuide(ActionGuideID id) const;

	/// <summary>攻撃の ID から攻撃名を取得</summary>
	const std::string& GetAttackName(ActionGuideID id) const;

private:
	std::unordered_map<std::string, ActionGuideID> attackIds_;
	std::unordered_map<ActionGuideID, std::string> attackNames_;
	ActionGuideID nextAttackId_ = kAttackIdBase;
};
