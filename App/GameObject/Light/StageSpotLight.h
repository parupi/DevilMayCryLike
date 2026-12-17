#pragma once
#include "World3D/Object/Object3d.h"

class DynamicSpotLight;

/// <summary>
/// レベルエディタで配置するスポットライト(ローカルの -Y 方向を照らす)
/// </summary>
class StageSpotLight : public Object3d {
public:
	struct Params {
		Vector3 color{0.8f, 0.88f, 1.0f};
		float intensity = 4.0f;
		float distance = 22.0f; // 届く距離[m]
		float decay = 0.012f; // 1/(1 + decay·d²) の減衰
		float outerAngle = 12.0f; // 外側の半角[度]。ここで光が消える
		float innerAngle = 7.0f; // 内側の半角[度]。ここまでは最も明るい
		float particleLighting = 1.0f; // 埃を照らす倍率（0 で照らさない）
		float volumetric = 1.0f; // 空気中に散る倍率（0 で散らない）
	};

	StageSpotLight(std::string objectName);
	~StageSpotLight() override;

	void Initialize() override;
	void Update(float deltaTime) override;

	void SetParams(const Params& params) { params_ = params; ApplyLightParams(); }
	const Params& GetParams() const { return params_; }
	// 編集用。書き換えたら ApplyLightParams() を呼ぶこと
	Params& GetParamsRef() { return params_; }

	/// <summary>現在のパラメータを実体のライトへ反映する（未生成なら何もしない）</summary>
	void ApplyLightParams();

	/// <summary>照らす向き（ワールド、正規化済み）</summary>
	Vector3 GetWorldDirection();
	/// <summary>光源の位置（ワールド）</summary>
	Vector3 GetWorldPosition();

private:
	DynamicSpotLight* light_ = nullptr; // 所有権は LightManager
	Params params_{};
};
