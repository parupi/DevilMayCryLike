#pragma once
#include <cstdint>
#include <string>
#include <vector>

/// <summary>
/// 合成結果を持ち回すための波形バッファ(float で持ち、鳴らす直前に量子化する)
/// </summary>
struct AudioBuffer {
	std::vector<float> samples;
	int sampleRate = 44100;
	int channels = 2;

	size_t FrameCount() const { return channels > 0 ? samples.size() / channels : 0; }
	float DurationSeconds() const;

	/// <summary>フレーム数を指定して0で確保し直す</summary>
	void Resize(size_t frameCount);
	void Clear();
	bool IsEmpty() const { return samples.empty(); }

	/// <summary>フレーム f のチャンネル ch</summary>
	float Sample(size_t frame, int channel) const;

	/// <summary>絶対値の最大</summary>
	float PeakLevel() const;
	/// <summary>RMS（体感音量の目安）</summary>
	float RmsLevel() const;

	/// <summary>ピークが target になるよう全体を掛ける</summary>
	void NormalizeTo(float targetPeak);
	/// <summary>-1〜1 に収める</summary>
	void ClipToRange();
	/// <summary>先頭と末尾に短いフェードを掛けてプチッというノイズを消す</summary>
	void ApplyEdgeFade(float seconds = 0.002f);

	/// <summary>XAudio2 に渡す 16bit PCM のバイト列</summary>
	std::vector<uint8_t> ToPCM16() const;

	/// <summary>16bit PCM の .wav として書き出す</summary>
	bool WriteWavFile(const std::string& filePath) const;
};
