#pragma once
#include <string>
#include <vector>
#include <Math/Vector3.h>
#include "Skeleton.h"

/// <summary>
/// CCD IK で動かす骨の並びと解き方の設定(effector はチェーンに入れない)
/// </summary>
struct IKChain {
	std::vector<std::string> jointNames;
	std::string effectorJoint;

	// 反復回数。腕程度なら 4〜8 で十分（増やすほど目標に寄るが、届かない目標では意味が薄い）
	int32_t iterations = 6;
	// これより近付いたら打ち切る距離（モデル空間）
	float tolerance = 0.005f;
	// 0 で補正なし、1 で解いた姿勢そのまま。アニメーションとの混ぜ具合
	float weight = 1.0f;
	// 1ジョイントが元の姿勢から曲がってよい最大角[度]
	// 入れないと腕が裏返る（肘が逆へ折れる）
	float maxAngleDegrees = 90.0f;
};

/// <summary>
/// 1フレームぶんの IK の注文
/// </summary>
struct IKRequest {
	IKChain chain;
	// スケルトン（モデル）空間の目標。ワールド座標を入れないこと
	Vector3 target{};
	bool active = false;

	// 末端の向きを合わせたいとき（手首を剣の向きへ、など）。空なら何もしない
	std::string alignJoint;
	Quaternion alignRotation = Identity();
	float alignWeight = 0.0f;
};

/// <summary>
/// CCD IK
/// </summary>
class IKSolver {
public:
	/// <summary>
	/// target はスケルトン空間で渡すこと(呼んだ側が最後に Skeleton::Update() を回すこと)
	/// </summary>
	static bool Solve(Skeleton& skeleton, const IKChain& chain, const Vector3& target, float* outError = nullptr);

	/// <summary>
	/// ジョイントの向きをモデル空間で指定した回転へ寄せる
	/// </summary>
	static bool AlignJoint(Skeleton& skeleton, const std::string& jointName, const Quaternion& targetRotationInModel, float weight);
};
