#pragma once
#include "GameObject/Character/Enemy/GruntMelee/GruntMelee.h"

/// <summary>
/// チュートリアル用の敵(練習台)
/// </summary>
class TutorialDummy : public GruntMelee {
public:
	TutorialDummy(std::string objectName) : GruntMelee(objectName) {}

	/// <summary>
	/// 練習台なので攻撃行動は行わない
	/// </summary>
	bool CanAttack() const override { return false; }

	/// <summary>練習台なので、斬ると木片が飛ぶ</summary>
	HitMaterial GetHitMaterial() const override { return HitMaterial::Wood; }

protected:
	/// <summary>
	/// 全チュートリアルが完了していれば true
	/// </summary>
	bool CanDie() const override;
};
