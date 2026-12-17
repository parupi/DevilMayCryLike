#pragma once
#include <string>
#include <vector>
#include <Math/Quaternion.h>
#include <Math/Vector3.h>
#include "Skeleton.h"

/// <summary>
/// 補正1つぶん
/// </summary>
struct BoneRotationEntry {
	std::string jointName;
	Quaternion rotation = Identity();
	// 0 で補正なし、1 で指定した回転そのまま。間は単位クォータニオンからの Slerp
	float weight = 1.0f;
	BoneRotationSpace space = BoneRotationSpace::Local;
};

/// <summary>
/// アニメーションが作ったポーズの上から、名前で指定したボーンへ回転を足す
/// </summary>
class BoneModifier {
public:
	/// <summary>
	/// 補正を登録する。同じボーン名がすでにあれば上書きする
	/// </summary>
	void Set(const std::string& jointName, const Quaternion& rotation, float weight = 1.0f, BoneRotationSpace space = BoneRotationSpace::Local);

	/// <summary>
	/// オイラー角[度]で登録する
	/// </summary>
	void SetEuler(const std::string& jointName, const Vector3& degrees, float weight = 1.0f, BoneRotationSpace space = BoneRotationSpace::Local);

	void Remove(const std::string& jointName);
	void Clear() { entries_.clear(); }
	bool Empty() const { return entries_.empty(); }

	// まとめて切る。登録内容は残るので、戻せば同じ補正が復活する
	void SetEnabled(bool enabled) { enabled_ = enabled; }
	bool IsEnabled() const { return enabled_; }

	/// <summary>
	/// 全体に掛かる倍率
	/// </summary>
	void SetGlobalWeight(float weight) { globalWeight_ = weight; }
	float GetGlobalWeight() const { return globalWeight_; }

	/// <summary>
	/// スケルトンへ適用する(呼んだ側が最後に Skeleton::Update() を回すこと)
	/// </summary>
	bool Apply(Skeleton& skeleton) const;

	// エディタ用。ゲーム側は Set / Remove を使うこと
	std::vector<BoneRotationEntry>& GetEntries() { return entries_; }
	const std::vector<BoneRotationEntry>& GetEntries() const { return entries_; }

private:
	std::vector<BoneRotationEntry> entries_;
	bool enabled_ = true;
	float globalWeight_ = 1.0f;
};
