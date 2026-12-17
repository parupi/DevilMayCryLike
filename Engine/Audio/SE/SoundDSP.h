#pragma once
#include <cstdint>
#include <vector>

/// <summary>
/// SE 合成に使う DSP 部品
/// </summary>
namespace SoundDSP {

	// 波形

	enum class WaveType {
		Sine,
		Square,
		Triangle,
		Saw,
		WhiteNoise,
		PinkNoise,
	};

	const char* ToString(WaveType type);
	WaveType WaveFromString(const char* name);
	/// <summary>ImGui のコンボ用</summary>
	const char* const* WaveTypeNames();
	int WaveTypeCount();

	/// <summary>
	/// 単一波形の発振器(ノイズも周波数を持つ)
	/// </summary>
	class Oscillator {
	public:
		void SetWaveType(WaveType type) { waveType_ = type; }
		WaveType GetWaveType() const { return waveType_; }

		void SetFrequency(float frequency) { frequency_ = frequency; }
		void SetSampleRate(float sampleRate) { sampleRate_ = sampleRate; }
		/// <summary>矩形波のデューティ比（0.5 で対称）</summary>
		void SetPulseWidth(float width) { pulseWidth_ = width; }
		/// <summary>FM</summary>
		void SetFM(float ratio, float amount) { fmRatio_ = ratio; fmAmount_ = amount; }

		void Reset(uint32_t seed = 12345u);

		/// <summary>1サンプル進めて値を返す</summary>
		float Next();
		/// <summary>sampleCount ぶん output へ書き出す</summary>
		void Process(float* output, int sampleCount);

	private:
		float NextNoiseSample();

		WaveType waveType_ = WaveType::Sine;
		float sampleRate_ = 44100.0f;
		float frequency_ = 440.0f;
		float pulseWidth_ = 0.5f;
		float fmRatio_ = 0.0f;
		float fmAmount_ = 0.0f;

		float phase_ = 0.0f; // 0〜1
		float fmPhase_ = 0.0f;

		// バリューノイズ用。phase_ でこの2つを補間する
		float heldNoise_ = 0.0f;
		float previousNoise_ = 0.0f;
		bool noiseStarted_ = false;
		uint32_t rngState_ = 12345u;
		// ピンクノイズ（Paul Kellet の近似）用の状態
		float pink_[7] = {};
	};

	// 包絡線

	/// <summary>
	/// ADSR に Hold を足したもの
	/// </summary>
	struct Envelope {
		float attack = 0.005f;
		float hold = 0.0f;
		float decay = 0.10f;
		float sustain = 0.0f; // 0〜1 のレベル。時間ではない
		float release = 0.05f;
		/// <summary>減衰の曲がり方。1 で直線、大きいほど最初に一気に落ちる</summary>
		float curve = 2.0f;

		/// <summary>時刻 t（秒）の音量</summary>
		float Evaluate(float t, float duration) const;
	};

	/// <summary>時間変化の曲線（ピッチスイープとフィルタスイープで共用）</summary>
	enum class SweepCurve {
		Linear,
		Exponential, // 周波数の変化は指数のほうが耳に自然
		EaseOut,
		EaseIn,
	};

	const char* ToString(SweepCurve curve);
	SweepCurve SweepFromString(const char* name);
	const char* const* SweepCurveNames();
	int SweepCurveCount();

	/// <summary>0〜1 の進捗を曲線に通す</summary>
	float ApplySweepCurve(SweepCurve curve, float t01);
	/// <summary>始点から終点へ</summary>
	float SweepValue(float from, float to, float t01, SweepCurve curve);

	// フィルタ

	enum class FilterType {
		None,
		LowPass,
		HighPass,
		BandPass,
	};

	const char* ToString(FilterType type);
	FilterType FilterFromString(const char* name);
	const char* const* FilterTypeNames();
	int FilterTypeCount();

	/// <summary>RBJ クックブックの双2次フィルタ</summary>
	class Biquad {
	public:
		void Configure(FilterType type, float sampleRate, float cutoff, float q);
		void Reset();
		float Process(float input);

	private:
		float b0_ = 1.0f, b1_ = 0.0f, b2_ = 0.0f, a1_ = 0.0f, a2_ = 0.0f;
		float x1_ = 0.0f, x2_ = 0.0f, y1_ = 0.0f, y2_ = 0.0f;
		bool passthrough_ = true;
	};

	// エフェクト

	/// <summary>
	/// tanh による軟らかい歪み
	/// </summary>
	float Distort(float input, float drive, float mix);

	/// <summary>
	/// 直流成分を取り除く
	/// </summary>
	void RemoveDCOffset(std::vector<float>& samples, int channels, int sampleRate);

	/// <summary>ディレイ（山彦）</summary>
	void ApplyDelay(std::vector<float>& samples, int channels, int sampleRate, float delaySeconds, float feedback, float mix);

	/// <summary>
	/// Freeverb 系の残響
	/// </summary>
	void ApplyReverb(std::vector<float>& samples, int channels, int sampleRate, float roomSize, float damping, float width, float mix);

	// 解析

	/// <summary>
	/// 振幅スペクトル(fftSize は2のべき乗)
	/// </summary>
	std::vector<float> ComputeSpectrum(const float* input, size_t count, size_t fftSize);

}
