#pragma once
#include <string>
#include <Math/Matrix4x4.h>

class BaseRenderer;
class SkinnedInstance;
class WorldTransform;

/// <summary>
/// スキンモデルのジョイントに、別オブジェクトのトランスフォームを追従させる
/// 親はオブジェクト本体ではなくレンダラーの WorldTransform にすること
/// </summary>
class BoneAttachment {
public:
	void Initialize(BaseRenderer* skinnedRenderer, const std::string& jointName);

	// ジョイントの現在行列を target へ流し込む。ポーズ更新後に呼ぶこと
	void Apply(WorldTransform* target) const;

	/// <summary>
	/// ジョイントの行列をキャラ本体のローカル空間で取り出す
	/// </summary>
	bool GetSocketMatrix(Matrix4x4& out) const;

	/// <summary>
	/// キャラ本体のローカル空間 → スケルトン空間 への変換行列
	/// </summary>
	bool GetModelSpaceMatrix(Matrix4x4& out) const;

	// 対象がスキンモデルで、そのジョイントが実在するか
	bool IsValid() const;

	const std::string& GetJointName() const { return jointName_; }
	void SetJointName(const std::string& jointName) { jointName_ = jointName; }

private:
	SkinnedInstance* instance_ = nullptr;
	// GetSocketMatrix がレンダラーのローカル行列を引くために持つ
	BaseRenderer* renderer_ = nullptr;
	std::string jointName_;
};
