#pragma once
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <d3d12.h>
#include "World3D/Object/Model/ModelStructs.h"
#include "Graphics/Resource/ResourceManager.h"
#include "Skeleton.h"
#include "AnimationPlayer.h"
#include "BoneModifier.h"
#include "IKSolver.h"

class SkinnedModel;
class SkinningResource;
class DirectXManager;
class SrvManager;

/// <summary>
/// スキンモデル1体ぶんの可変状態
/// </summary>
class SkinnedInstance {
public:
	~SkinnedInstance();

	void Initialize(SkinnedModel* asset);

	// アニメーションを進めてポーズを作り、行列パレットへ書き込む
	void Update(float deltaTime);
	// CSスキニングを発行する
	void DispatchSkinning();

	AnimationPlayer* GetPlayer() { return player_.get(); }
	const AnimationPlayer* GetPlayer() const { return player_.get(); }
	Skeleton* GetSkeleton() { return &skeleton_; }
	const Skeleton* GetSkeleton() const { return &skeleton_; }

	/// <summary>
	/// ボーン補正
	/// </summary>
	BoneModifier* GetBoneModifier() { return &boneModifier_; }
	const BoneModifier* GetBoneModifier() const { return &boneModifier_; }

	/// <summary>
	/// ポーズ後処理の差し込み口(同じ key は上書き)
	/// </summary>
	void AddPoseCallback(const std::string& key, std::function<void(Skeleton&)> callback);
	void RemovePoseCallback(const std::string& key);

	/// <summary>
	/// IK の注文
	/// </summary>
	void SetIKRequest(const IKRequest& request) { ikRequest_ = request; }
	const IKRequest& GetIKRequest() const { return ikRequest_; }
	/// <summary>直近に解いた IK の到達誤差（モデル空間の距離）</summary>
	float GetIKError() const { return ikError_; }

	SkinnedModel* GetAsset() const { return asset_; }

	size_t GetMeshCount() const { return meshOutputs_.size(); }
	// 変形後の頂点バッファ。描画時はメッシュ本来のVBVではなくこちらを使う
	const D3D12_VERTEX_BUFFER_VIEW& GetOutputVBV(size_t meshIndex) const;

private:
	void CreatePalette(uint32_t jointCount);
	void CreateMeshOutput(const SkinningResource* shared);

private:
	// メッシュ1つぶんの出力側リソース
	struct MeshOutput {
		const SkinningResource* shared = nullptr;
		BufferHandle outputHandle = kInvalidBufferHandle;
		BufferHandle infoHandle = kInvalidBufferHandle;
		uint32_t uavIndex = UINT32_MAX;
		D3D12_GPU_DESCRIPTOR_HANDLE uav{};
		D3D12_VERTEX_BUFFER_VIEW vbv{};
		uint32_t vertexCount = 0;
	};

	SkinnedModel* asset_ = nullptr;
	DirectXManager* dxManager_ = nullptr;
	SrvManager* srvManager_ = nullptr;

	Skeleton skeleton_;
	std::unique_ptr<AnimationPlayer> player_;
	// ポーズ後処理
	BoneModifier boneModifier_;
	IKRequest ikRequest_;
	float ikError_ = 0.0f;
	std::vector<std::pair<std::string, std::function<void(Skeleton&)>>> poseCallbacks_;

	// モデル全体で1つの行列パレット
	BufferHandle paletteHandle_ = kInvalidBufferHandle;
	WellForGPU* mappedPalette_ = nullptr;
	uint32_t paletteSrvIndex_ = UINT32_MAX;
	D3D12_GPU_DESCRIPTOR_HANDLE paletteSRV_{};
	uint32_t jointCount_ = 0;

	std::vector<MeshOutput> meshOutputs_;
};
