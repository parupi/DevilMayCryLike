#pragma once
#include "World3D/Object/Model/ModelStructs.h"

/// <summary>
/// ボーン補正で回す軸の空間
/// </summary>
enum class BoneRotationSpace {
	Local,
	Parent,
	Model,
};

/// <summary>
/// ジョイント階層と現在のポーズ(コピーするのでGPUリソースは持たせないこと)
/// </summary>
class Skeleton {
public:
	// ノード階層からジョイントを組み立てる（アセット側で1回だけ）
	void BuildFromNode(const Node& rootNode);

	// ポーズを触ったら必ず最後に呼ぶ
	void Update();

	/// <summary>
	/// index とその子孫だけ行列を作り直す
	/// </summary>
	void UpdateSubtree(int32_t index);

	// ポーズ操作
	// クリップの姿勢を適用する。チャンネルを持たないジョイントはバインドポーズへ戻る
	void ApplyClip(const AnimationData* clip, float time);

	/// <summary>
	/// マスクで指定したジョイントにだけクリップを重ねる
	/// </summary>
	void ApplyClipMasked(const AnimationData* clip, float time, const std::vector<uint8_t>& mask, float weight);

	/// <summary>
	/// rootJointName とその子孫のマスクを作る
	/// </summary>
	bool BuildSubtreeMask(const std::string& rootJointName, std::vector<uint8_t>& outMask) const;
	// 現在のポーズを取り出す（ブレンド元の固定に使う）
	void CapturePose(std::vector<QuaternionTransform>& out) const;
	// src から現在のポーズへ t で補間する。t=0でsrc、t=1で現在のまま
	void BlendFromPose(const std::vector<QuaternionTransform>& src, float t);
	// バインドポーズへ戻す
	void ResetToBindPose();

	// ボーン補正
	// <summary>
	// ジョイントへ補正回転を足す(呼んだ側が最後に Update() を回すこと)
	// </summary>
	bool AddJointRotation(int32_t index, const Quaternion& delta, BoneRotationSpace space);
	bool AddJointRotation(const std::string& name, const Quaternion& delta, BoneRotationSpace space);

	/// <summary>
	/// ジョイントのスケルトン空間での回転
	/// </summary>
	Quaternion GetSkeletonSpaceRotation(int32_t index) const;

	// 見つからなければ -1
	int32_t FindJointIndex(const std::string& name) const;

	/// <summary>ジョイントのスケルトン空間での位置</summary>
	Vector3 GetJointPosition(int32_t index) const;

	/// <summary>
	/// ポーズを直接書き換える用(触ったら Update() か UpdateSubtree() を呼ぶこと)
	/// </summary>
	QuaternionTransform* GetJointTransform(int32_t index);

	const Matrix4x4& GetJointMatrix(const std::string& name) const;
	// 見つからなければ nullptr。武器のボーン追従などはこちらを使う
	const Joint* FindJoint(const std::string& name) const;
	Joint* FindJoint(const std::string& name);

	size_t GetJointCount() const { return skeletonData_.joints.size(); }

	const SkeletonData& GetSkeletonData() const { return skeletonData_; }

	std::vector<std::pair<std::string, Matrix4x4>> GetBoneMatrices() const;

private:
	// NodeからJointを作る
	int32_t CreateJoint(const Node& node, const std::optional<int32_t>& parent, std::vector<Joint>& joints);

private:
	SkeletonData skeletonData_;
};
