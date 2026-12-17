#pragma once
#include "Graphics/Device/DirectXManager.h"
#include "Graphics/Rendering/PSO/PSOManager.h"
class BaseOffScreen {
public:
	virtual ~BaseOffScreen() = default;

	virtual void Update() = 0;
	virtual void Draw() = 0;

	virtual void SetInputTexture(D3D12_GPU_DESCRIPTOR_HANDLE handle) { inputSrv_ = handle; };
	// 最終的な出力先のRTV
	virtual void SetOutputRTV(D3D12_CPU_DESCRIPTOR_HANDLE rtv) { outputRtv_ = rtv; };
	bool IsActive() const { return isActive_; };
	// エディタから切り替えられるよう基底に置く
	void SetActive(bool flag) { isActive_ = flag; }
	std::string GetName() { return name_; }
protected:
	DirectXManager* dxManager_ = nullptr;
	PSOManager* psoManager_ = nullptr;

	bool isActive_ = false;
	D3D12_GPU_DESCRIPTOR_HANDLE inputSrv_;
	D3D12_CPU_DESCRIPTOR_HANDLE outputRtv_{};
	std::string name_;
};

