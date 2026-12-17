#pragma once
#include <World3D/WorldTransform.h>
#include <Math/Vector4.h>
#include <memory>
#include <string>
class BaseModel;
class SkinnedInstance;

// 描画パス固有の機能は IDeferredDrawable / IShadowCaster を参照
class BaseRenderer {
public:
	virtual ~BaseRenderer() = default;

	virtual void Update(WorldTransform* parentTransform) = 0;
	virtual void Draw() = 0;
#ifdef _DEBUG
	virtual void DebugGui(size_t index) = 0;
#endif // DEBUG

	virtual WorldTransform* GetWorldTransform() const = 0;
	virtual BaseModel* GetModel() const = 0;
	// スキンモデルを描くレンダラーだけが返す。CSスキニングの対象を集めるのに使う
	virtual SkinnedInstance* GetSkinnedInstance() const { return nullptr; }

	// レンダラー単位のDissolve上書き(-1で無効)
	void SetDissolveThreshold(float t) { dissolveThreshold_ = t; }
	float GetDissolveThreshold() const { return dissolveThreshold_; }
	void SetDissolveEdgeWidth(float w) { dissolveEdgeWidth_ = w; }
	void SetDissolveEdgeColor(const Vector4& color) { dissolveEdgeColor_ = color; }

	// レンダラー単位のエミッシブティント
	void SetEmissiveTint(const Vector4& color) { emissiveTint_ = color; }
	const Vector4& GetEmissiveTint() const { return emissiveTint_; }

	// 環境オブジェクトか
	void SetEnvironmentSurface(bool flag) { environmentSurface_ = flag; }
	bool IsEnvironmentSurface() const { return environmentSurface_; }

	std::string name_;
	bool isAlive = true;

protected:
	std::unique_ptr<WorldTransform> localTransform_;

	float dissolveThreshold_ = -1.0f;
	float dissolveEdgeWidth_ = 0.05f;
	Vector4 dissolveEdgeColor_ = {1.0f, 0.3f, 0.0f, 8.0f};
	Vector4 emissiveTint_ = {0.0f, 0.0f, 0.0f, 0.0f};
	bool environmentSurface_ = false;
};

