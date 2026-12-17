#pragma once
#include "AudioBuffer.h"
#include "SoundDefinition.h"

/// <summary>
/// SoundDefinition から波形を焼く
/// </summary>
namespace SoundSynth {

	/// <summary>SE 全体を焼く</summary>
	AudioBuffer Render(const SoundDefinition& definition);

	/// <summary>
	/// レイヤー1本だけを焼く
	/// </summary>
	AudioBuffer RenderLayer(const SELayer& layer, int sampleRate);

}
