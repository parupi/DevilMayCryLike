#pragma once
#include <string>
#include "Math/Vector3.h"
#include "Math/Vector4.h"

class DynamicPointLight;

/// <summary>
/// キャラクターに追従するポイントライト
/// </summary>
class CharacterLight {
public:
	CharacterLight() = default;
	~CharacterLight();

	/// <summary>初期化処理</summary>
	/// <param name="name">ライト名(重複しないこと)</param>
	/// <param name="color">ライトの色</param>
	void Initialize(const std::string& name, const Vector4& color);

	/// <summary>更新処理</summary>
	/// <param name="ownerPosition">キャラクターのワールド座標</param>
	void Update(const Vector3& ownerPosition, float deltaTime);

	/// <summary>攻撃ヒット時のフラッシュを開始する（ひときわ強く光り、減衰して戻る）</summary>
	void Flash();

	/// <summary>ライトの有効/無効を切り替える（未出現時・死亡時に消灯する）</summary>
	void SetEnabled(bool enabled);

	/// <summary>
	/// ライトの色を一時的に上書きする
	/// </summary>
	void SetColorOverride(const Vector4& color);
	/// <summary>色の上書きを解除して Initialize 時の色に戻す</summary>
	void ClearColorOverride();

	/// <summary>
	/// 明るさの倍率を設定する
	/// </summary>
	void SetIntensityScale(float scale) { intensityScale_ = scale; }

	// 調整用アクセッサ
	void SetBaseIntensity(float intensity) { baseIntensity_ = intensity; }
	void SetBaseRadius(float radius) { baseRadius_ = radius; }
	void SetHeightOffset(float offset) { heightOffset_ = offset; }

private:
	// フラッシュの調整パラメータ
	static constexpr float kFlashIntensityScale = 6.0f; // フラッシュ最大時の明るさ倍率
	static constexpr float kFlashRadiusScale = 1.5f; // フラッシュ最大時の半径倍率
	static constexpr float kFlashDuration = 0.25f; // 元の明るさに戻るまでの時間

	DynamicPointLight* light_ = nullptr; // 所有権は LightManager

	Vector4 baseColor_ = {1.0f, 1.0f, 1.0f, 1.0f}; // Initialize時の色

	float baseIntensity_ = 1.2f; // 通常時の明るさ
	float baseRadius_ = 8.0f; // 通常時のライトが届く距離
	float heightOffset_ = 1.2f; // キャラクター原点からの高さオフセット
	float intensityScale_ = 1.0f; // 明るさの倍率

	float flashTimer_ = 0.0f; // フラッシュの残り時間
};
