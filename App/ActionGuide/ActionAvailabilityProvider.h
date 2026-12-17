#pragma once
#include "ActionGuideTypes.h"
#include "ActionGuideContext.h"

#include <string>
#include <vector>

class Player;
class ActionGuideCatalog;
struct ActionGuideSettings;

/// <summary>評価の対象になる1項目</summary>
struct ActionGuideCandidate {
	ActionGuideID id = 0;
	InputBinding binding;
	ActionGuideCategory category = ActionGuideCategory::RootAttack;
};

/// <summary>
/// 既存の遷移条件を参照するアダプター
/// </summary>
class IActionAvailabilityProvider {
public:
	virtual ~IActionAvailabilityProvider() = default;

	/// <summary>今の状態で候補になる行動を集める</summary>
	virtual void CollectCandidates(const ActionGuideContext& context, std::vector<ActionGuideCandidate>& out) const = 0;

	/// <summary>候補を評価する(queued には先行入力で押してあるかを返す)</summary>
	virtual ActionAvailability Evaluate(const ActionGuideCandidate& candidate, const ActionGuideContext& context, bool& queued) const = 0;
};

/// <summary>
/// プレイヤーの戦闘ロジックを読むだけの実装(条件式をここに書き写さないこと)
/// </summary>
class PlayerActionAvailability : public IActionAvailabilityProvider {
public:
	PlayerActionAvailability(Player& player, ActionGuideCatalog& catalog, const ActionGuideSettings& settings) : player_(player), catalog_(catalog), settings_(settings) {}

	void CollectCandidates(const ActionGuideContext& context, std::vector<ActionGuideCandidate>& out) const override;
	ActionAvailability Evaluate(const ActionGuideCandidate& candidate, const ActionGuideContext& context, bool& queued) const override;

private:
	/// <summary>このボタンで出るルート攻撃を集める</summary>
	void CollectRootAttacks(InputAction button, ActionGuideCategory category, std::vector<ActionGuideCandidate>& out) const;
	/// <summary>攻撃名から候補を作る</summary>
	bool MakeAttackCandidate(const std::string& attackName, InputAction button, ActionGuideCategory category, ActionGuideCandidate& out) const;

	Player& player_;
	ActionGuideCatalog& catalog_;
	const ActionGuideSettings& settings_;
};
