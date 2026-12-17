#pragma once
#include <World3D/Object/Model/ModelStructs.h>
#include "Graphics/Resource/ResourceManager.h"

class DirectXManager;
class SrvManager;

/// <summary>
/// スキニングの入力側GPUリソース
/// </summary>
class SkinningResource {
public:
	~SkinningResource();

	void Initialize(
		const SkinnedMeshData& meshData,
		const std::map<std::string, JointWeightData>& skinClusterData,
		const SkeletonData& bindSkeleton,
		DirectXManager* dxManager,
		SrvManager* srvManager);

	uint32_t GetVertexCount() const { return vertexCount_; }

	D3D12_GPU_DESCRIPTOR_HANDLE GetInputVertexSRV() const { return inputVertexSRV_; }
	D3D12_GPU_DESCRIPTOR_HANDLE GetInfluenceSRV() const { return influenceSRV_; }

private:
	void CreateInfluence(const SkinnedMeshData& meshData, const std::map<std::string, JointWeightData>& skinClusterData, const SkeletonData& bindSkeleton);
	void CreateInputVertex(const SkinnedMeshData& meshData);

private:
	DirectXManager* dxManager_ = nullptr;
	SrvManager* srvManager_ = nullptr;

	uint32_t vertexCount_ = 0;

	BufferHandle influenceHandle_ = kInvalidBufferHandle;
	BufferHandle inputVertexHandle_ = kInvalidBufferHandle;

	uint32_t influenceSrvIndex_ = UINT32_MAX;
	uint32_t inputVertexSrvIndex_ = UINT32_MAX;

	D3D12_GPU_DESCRIPTOR_HANDLE influenceSRV_{};
	D3D12_GPU_DESCRIPTOR_HANDLE inputVertexSRV_{};
};
