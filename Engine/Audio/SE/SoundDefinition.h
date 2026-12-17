#pragma once
#include <string>
#include <vector>

#include "SoundDSP.h"

/// <summary>
/// 音源1本ぶんの設定
/// </summary>
struct SELayer {
	std::string name = "Layer";
	bool enabled = true;

	// 音源（Phase 2）
	SoundDSP::WaveType wave = SoundDSP::WaveType::Sine;
	/// <summary>ピッチエンベロープが無効なときの周波数</summary>
	float frequency = 440.0f;
	/// <summary>矩形波のデューティ比</summary>
	float pulseWidth = 0.5f;
	/// <summary>FM の変調比（搬送波に対する倍率）</summary>
	float fmRatio = 0.0f;
	/// <summary>FM の深さ</summary>
	float fmAmount = 0.0f;
	/// <summary>ノイズの乱数シード</summary>
	int noiseSeed = 12345;

	// 時間（Phase 3）
	/// <summary>このレイヤーの長さ（秒）</summary>
	float duration = 0.25f;
	/// <summary>SE の先頭から何秒遅れて鳴り出すか</summary>
	float startDelay = 0.0f;

	// 音量とパン（Phase 1/3）
	float volume = 0.8f;
	/// <summary>-1 で左、+1 で右</summary>
	float pan = 0.0f;
	SoundDSP::Envelope envelope{};

	// ピッチエンベロープ（Phase 3）
	bool pitchSweepEnabled = false;
	float pitchStart = 2000.0f;
	float pitchEnd = 500.0f;
	/// <summary>掃引に掛ける秒数</summary>
	float pitchSweepTime = 0.0f;
	SoundDSP::SweepCurve pitchCurve = SoundDSP::SweepCurve::Exponential;

	// レイヤー専用フィルタ（Phase 4）
	SoundDSP::FilterType filterType = SoundDSP::FilterType::None;
	float filterCutoff = 2000.0f;
	float filterResonance = 0.707f;
	/// <summary>カットオフも掃引するか</summary>
	bool filterSweepEnabled = false;
	float filterCutoffEnd = 500.0f;
};

/// <summary>歪み（Phase 4.4）</summary>
struct SEDistortion {
	bool enabled = false;
	float drive = 4.0f;
	float mix = 1.0f;
};

/// <summary>ディレイ（Phase 4.5）</summary>
struct SEDelay {
	bool enabled = false;
	float time = 0.12f;
	float feedback = 0.35f;
	float mix = 0.4f;
};

/// <summary>残響（Phase 4.6）</summary>
struct SEReverb {
	bool enabled = false;
	float roomSize = 0.5f;
	float damping = 0.5f;
	float width = 1.0f;
	float mix = 0.3f;
};

/// <summary>
/// SE 1つぶんの定義
/// </summary>
struct SoundDefinition {
	std::string name = "NewSound";
	int sampleRate = 44100;
	float masterVolume = 1.0f;
	/// <summary>書き出す前にピークを normalizePeak へ揃えるか</summary>
	bool normalize = true;
	float normalizePeak = 0.95f;
	/// <summary>同時に鳴った音を捌く優先度</summary>
	int priority = 50;

	std::vector<SELayer> layers;

	SEDistortion distortion{};
	SEDelay delay{};
	SEReverb reverb{};

	SoundDSP::FilterType masterFilterType = SoundDSP::FilterType::None;
	float masterFilterCutoff = 8000.0f;
	float masterFilterResonance = 0.707f;

	/// <summary>レイヤーの遅延と長さから決まる、エフェクト前の音の長さ（秒）</summary>
	float GetLayerDuration() const;
	/// <summary>エフェクトの尾を含めた最終的な長さ（秒）</summary>
	float GetTotalDuration() const;
};

/// <summary>
/// .sound の読み書き(パラメータが増えたらここも足すこと)
/// </summary>
namespace SoundFile {

	/// <summary>拡張子を含むパス</summary>
	std::string MakeFilePath(const std::string& soundName);

	/// <summary>ファイルがあるか</summary>
	bool Exists(const std::string& soundName);

	/// <summary>読み込む。ファイルが無い・壊れている場合は false（起動は止めない）</summary>
	bool Load(const std::string& soundName, SoundDefinition& outDefinition);

	/// <summary>書き出す</summary>
	bool Save(const SoundDefinition& definition);

	/// <summary>削除する</summary>
	bool Delete(const std::string& soundName);

	/// <summary>.sound の名前一覧</summary>
	std::vector<std::string> ListNames();

}
