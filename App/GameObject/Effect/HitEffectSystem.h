#pragma once
#include <string>
#include "GameObject/Effect/HitStop.h"
#include "Math/Vector2.h"
#include "Math/Vector3.h"

class GameCamera;
class Player;
class GlobalVariables;

/// <summary>
/// 攻撃が当たった1回ぶんの演出リクエスト
/// </summary>
struct HitEffectRequest {
	/// <summary>ヒット位置（ワールド座標）</summary>
	Vector3 position{};
	/// <summary>飛散方向</summary>
	Vector3 direction{0.0f, 1.0f, 0.0f};
	/// <summary>攻撃の強さ</summary>
	HitStopStrength strength = HitStopStrength::Medium;

	/// <summary>ヒットストップの長さ[秒]</summary>
	float hitStopTime = 0.0f;
	/// <summary>ヒットストップ中の揺れ幅</summary>
	float hitStopIntensity = 0.0f;

	/// <summary>
	/// スーパーアーマー等で弾かれたヒットか
	/// </summary>
	bool isArmorHit = false;

	/// <summary>
	/// 再生するVFX(空なら再生しない)
	/// </summary>
	std::string vfxName;

	/// <summary>当たった相手の材質ごとの追加VFX（骨の欠片・硬い鱗の火花など）</summary>
	std::string materialVfxName;

	/// <summary>VFXの大きさの倍率</summary>
	float sizeScale = 1.0f;

	/// <summary>
	/// コントローラーの振動
	/// </summary>
	float rumbleLow = 0.0f;
	float rumbleHigh = 0.0f;
	float rumbleDuration = 0.0f;
};

/// <summary>
/// 攻撃ヒット時の演出をまとめるクラス
/// </summary>
class HitEffectSystem {
public:
	static HitEffectSystem& GetInstance();

	/// <summary>
	/// 初期化処理
	/// </summary>
	void Initialize(GameCamera* camera, Player* player);
	/// <summary>
	/// 終了処理(参照を切らないと次のシーンで宙吊りになるので必ず呼ぶこと)
	/// </summary>
	void Finalize();

	/// <summary>ヒット演出をまとめて再生する</summary>
	void Play(const HitEffectRequest& request);

#ifdef _DEBUG
	// エディタ用
	static constexpr const char* GetEditorGroupName() { return kGroupName; }
	static std::string MakeEditorKey(HitStopStrength strength, bool isArmorHit, const char* suffix) {
		return MakeKey(strength, isArmorHit, suffix);
	}
	const GameCamera* GetCamera() const { return camera_; }
	const Player* GetPlayer() const { return player_; }
	bool IsReady() const { return global_ != nullptr; }
#endif // _DEBUG

private:
	HitEffectSystem() = default;
	~HitEffectSystem() = default;
	HitEffectSystem(const HitEffectSystem&) = delete;
	HitEffectSystem& operator=(const HitEffectSystem&) = delete;

	/// <summary>攻撃の強さごとの演出量</summary>
	struct Preset {
		float particleScale; // VFXの発生数倍率
		float shakeTrauma; // カメラに加えるトラウマ量[0,1]
	};

	/// <summary>コントローラーを震わせる（攻撃の値 × 全体の倍率</summary>
	void PlayRumble(const HitEffectRequest& request);
	/// <summary>GlobalVariables から現在のプリセットを読む</summary>
	Preset LoadPreset(HitStopStrength strength, bool isArmorHit) const;
	/// <summary>ワールド座標を画面UV(0〜1)に変換する</summary>
	static Vector2 CalcScreenUV(const Vector3& worldPosition);

	/// <summary>GlobalVariables のキー名を作る</summary>
	static std::string MakeKey(HitStopStrength strength, bool isArmorHit, const char* suffix);

	// 所有しない。シーンの寿命に紐づくので Finalize() で切る
	GameCamera* camera_ = nullptr;
	Player* player_ = nullptr;

	GlobalVariables* global_ = nullptr;

	static constexpr const char* kGroupName = "HitEffect";
};
