#pragma once
#include <Math/Vector2.h>
#include <Math/Vector4.h>
#include <array>
#include <cstdint>
#include <random>

class Sprite;

/// <summary>
/// プレイヤーのHPバー(画面左上)
/// </summary>
class PlayerHealthBar {
public:
	// 瀕死とみなすHPの割合(心音もこれを見るので変えるときは注意)
	static constexpr float kLowHealthRatio = 0.25f;

	/// <summary>
	/// 初期化処理
	/// </summary>
	void Initialize(int32_t maxHp);

	/// <summary>
	/// 更新処理
	/// </summary>
	/// <param name="hp">今のHP</param>
	/// <param name="maxHp">最大HP</param>
	/// <param name="alpha">全体の濃さ</param>
	void Update(int32_t hp, int32_t maxHp, float alpha);

private:
	// 火花1粒
	struct Spark {
		Sprite* sprite = nullptr;
		Vector2 position{};
		Vector2 velocity{};
		float life = 0.0f;
		float maxLife = 0.0f;
	};

	// 被弾したときの処理
	void OnDamaged(float previousRatio, float newRatio);
	// 火花を出す
	void EmitSparks(float x, float y, int32_t count);
	// 白ゲージの更新
	void UpdateDelayGauge(float dt);
	// 火花の更新
	void UpdateSparks(float dt);
	// スプライトの配置
	void ApplyLayout(float alpha);
	// 四角形のスプライトを作る
	Sprite* CreateRect(const char* name, const char* texture = "white.png");

private:
	// レイアウト
	static constexpr float kLeft = 44.0f;
	static constexpr float kBarY = 40.0f;
	static constexpr float kBarWidth = 300.0f;
	static constexpr float kBarHeight = 12.0f;
	static constexpr float kFramePad = 3.0f;

	// 演出の時間
	static constexpr float kDelayHoldTime = 0.15f;
	static constexpr float kDelayCatchUpTime = 0.35f;
	static constexpr float kHitFlashTime = 0.12f;
	static constexpr float kShakeTime = 0.18f;
	static constexpr float kShakeAmplitude = 5.0f;
	static constexpr float kLowHealthPulseSpeed = 6.0f;

	static constexpr int32_t kSparkCount = 10;

	// フレーム
	Sprite* shadow_ = nullptr;
	Sprite* frame_ = nullptr;
	Sprite* frameLineTop_ = nullptr;
	Sprite* frameLineBottom_ = nullptr;

	// ゲージ
	Sprite* background_ = nullptr;
	Sprite* delay_ = nullptr;
	Sprite* hp_ = nullptr;
	Sprite* hpGloss_ = nullptr;
	Sprite* hpEdge_ = nullptr;
	Sprite* flash_ = nullptr;

	// 左端の飾り
	Sprite* capOuter_ = nullptr;
	Sprite* capInner_ = nullptr;

	std::array<Spark, kSparkCount> sparks_{};

	bool initialized_ = false;
	int32_t lastHp_ = 0;
	float hpRatio_ = 1.0f;
	float delayRatio_ = 1.0f;
	float delayFrom_ = 1.0f;
	float delayHoldTimer_ = 0.0f;
	float delayCatchUpTimer_ = 0.0f;
	float hitFlashTimer_ = 0.0f;
	float shakeTimer_ = 0.0f;
	float pulseTime_ = 0.0f;

	std::mt19937 rng_{std::random_device{}()};
};
