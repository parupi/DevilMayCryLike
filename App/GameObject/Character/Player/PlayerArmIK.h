#pragma once
#include <string>
#include <vector>
#include <Math/Vector3.h>
#include <Math/Quaternion.h>
#include "World3D/Object/Model/Animation/BoneAttachment.h"
#include "World3D/Object/Model/Animation/IKSolver.h"

class BaseRenderer;

/// <summary>
/// 攻撃を振っている間だけ、剣を握る手へ腕を向ける CCD IK
/// 目標はプレイヤーのローカル空間で受け取る
/// </summary>
class PlayerArmIK {
public:
	/// <summary>プレイヤーのモデルレンダラーを渡す</summary>
	void Initialize(BaseRenderer* modelRenderer);

	/// <summary>
	/// 更新処理(スキンのポーズ更新より前に呼ぶこと)
	/// </summary>
	void Update(bool wantIK, const Vector3& holdPositionLocal, const Quaternion& holdRotationLocal, float deltaTime);

	float GetWeight() const { return weight_; }
	bool IsReady() const { return ready_; }

#ifdef _DEBUG
	/// <summary>調整UI（Player ウィンドウから呼ばれる）</summary>
	void DrawEditor();
	/// <summary>目標と腕のチェーンをワールドに線で描く</summary>
	void DrawDebug(const class WorldTransform* playerTransform) const;
#endif // _DEBUG

private:
	void LoadParams();

	BaseRenderer* renderer_ = nullptr;
	// モデル空間への変換を引くためだけに持つ（追従はさせない）
	BoneAttachment space_;
	bool ready_ = false;

	// 0=アニメーションのまま、1=IK の結果そのまま。振りの出入りで滑らかに動かす
	float weight_ = 0.0f;
	// 直近の到達誤差[モデル空間]。エディタ表示用
	float lastError_ = 0.0f;
	// 直近の目標（プレイヤーのローカル空間）。デバッグ描画用
	Vector3 lastTargetLocal_{};

	// GlobalVariables "PlayerArmIK"
	bool enabled_ = true;
	float strength_ = 1.0f; // 効き具合の上限
	float blendSpeed_ = 20.0f; // 振りの出入りでウェイトが動く速さ
	float wristWeight_ = 1.0f; // 手首を剣の向きへ合わせる強さ
	int32_t iterations_ = 6;
	float maxAngleDegrees_ = 90.0f;
	bool drawDebug_ = false;

	// 根→末端の順。effector は目標へ寄せたい手
	std::vector<std::string> chainJoints_{"Shoulder.R", "UpperArm.R", "LowerArm.R"};
	std::string effectorJoint_ = "Palm.R";

	static constexpr const char* kGroupName = "PlayerArmIK";
	static constexpr const char* kDirectoryName = "Player";
	static constexpr int32_t kMaxChainJoints = 4;
};
