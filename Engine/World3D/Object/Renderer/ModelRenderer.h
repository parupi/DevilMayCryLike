#pragma once
#include "BaseRenderer.h"
#include "IDeferredDrawable.h"
#include "IShadowCaster.h"
#include <World3D/Object/Model/Model.h>
#include <World3D/Object/Model/Animation/SkinnedInstance.h>
#include "World3D/Camera/BaseCamera.h"
#include <World3D/Camera/CameraManager.h>

class ModelRenderer : public BaseRenderer, public IDeferredDrawable, public IShadowCaster {
public:
	ModelRenderer(const std::string& renderName, const std::string& filePath);
	~ModelRenderer() = default;

	void Update(WorldTransform* parentTransform) override;
	void Draw() override;
	void DrawGBuffer() override;
	void DrawShadow() override;
	bool GetShadowBoundingSphere(Vector3& outCenter, float& outRadius) const override;
	// カメラのカリングも影と同じ球を使う（スキンモデルは false＝常に描く）
	bool GetCullingSphere(Vector3& outCenter, float& outRadius) const override { return GetShadowBoundingSphere(outCenter, outRadius); }

	void SetModel(const std::string& filePath);

	/// <summary>
	/// 同じモデルとまとめて描いてよいか(カメラに追従して動かす物には立てないこと)
	/// </summary>
	void SetInstanced(bool instanced) { instanced_ = instanced; }
	bool IsInstanced() const { return instanced_; }
	// 今このフレームにまとめて描けるか（スキン・ディゾルブ中・発光中は1個ずつ描く）
	bool CanDrawInstanced() const;
	bool SubmitInstanced() override;
	bool SubmitShadowInstanced() override;

#ifdef _DEBUG
	void DebugGui(size_t index) override;
#endif // DEBUG

	WorldTransform* GetWorldTransform() const override { return localTransform_.get(); }
	BaseModel* GetModel() const override { return model_; }
	SkinnedInstance* GetSkinnedInstance() const override { return skinnedInstance_.get(); }

	// スキンモデルのときだけ有効。アニメーションの再生はここから行う
	AnimationPlayer* GetAnimationPlayer() const;

private:
	BaseModel* model_;
	BaseCamera* camera_ = nullptr; // Update()で毎フレーム更新

	// このレンダラー専用のポーズと変形後頂点
	std::unique_ptr<SkinnedInstance> skinnedInstance_;

	bool instanced_ = false;
};

