#pragma once
#include "ActionGuideTypes.h"
#include "ActionGuideContext.h"
#include "ActionAvailabilityProvider.h"

#include <vector>

class ActionGuideCatalog;
struct ActionGuideSettings;

/// <summary>ガイドをいつ出すか</summary>
enum class ActionGuideMode : int32_t {
	Off = 0, ///< 出さない
	BattleOnly = 1, ///< 戦闘中だけ
	Always = 2, ///< 常に
};

/// <summary>
/// 候補の取得・評価・並べ替えをするクラス
/// </summary>
class ActionGuideSystem {
public:
	void Update(const ActionGuideContext& context, const IActionAvailabilityProvider& provider, const ActionGuideCatalog& catalog, const ActionGuideSettings& settings, ActionGuideMode mode);

	const ActionGuideViewModel& GetViewModel() const { return viewModel_; }

	/// <summary>前のフレームから中身が変わったか</summary>
	bool IsChanged() const { return changed_; }

	/// <summary>ガイドを隠している理由</summary>
	const char* GetHiddenReason() const { return hiddenReason_; }
	/// <summary>最後に使った状態</summary>
	const ActionGuideContext& GetLastContext() const { return lastContext_; }

	/// <summary>
	/// 今動いているガイドを取得(エディタ用)
	/// </summary>
	static const ActionGuideSystem* GetCurrent() { return current_; }
	static void SetCurrent(const ActionGuideSystem* system) { current_ = system; }

private:
	ActionGuideViewModel viewModel_;
	bool changed_ = false;
	const char* hiddenReason_ = "";
	ActionGuideContext lastContext_;
	static inline const ActionGuideSystem* current_ = nullptr;
	std::vector<ActionGuideCandidate> candidates_;
};
