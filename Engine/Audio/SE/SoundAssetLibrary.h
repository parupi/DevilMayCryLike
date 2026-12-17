#pragma once
#include <string>
#include <vector>

#include "AudioBuffer.h"
#include "SoundDefinition.h"

/// <summary>
/// .sound をゲームから鳴らせる形にする
/// </summary>
namespace SoundAssets {

	/// <summary>.sound の名前一覧</summary>
	std::vector<std::string> ListNames();

	/// <summary>その名前の .sound があるか</summary>
	bool Exists(const std::string& name);

	/// <summary>
	/// 読み込み・合成・登録をまとめて済ませる
	/// </summary>
	/// <returns>鳴らせる状態になったら true</returns>
	bool Preload(const std::string& name);

	/// <summary>定義に書かれた優先度</summary>
	int GetPriority(const std::string& name);

	/// <summary>
	/// 編集中の定義をその場で焼いて入れ直す
	/// </summary>
	/// <param name="registerName">登録する名前(空なら definition.name)</param>
	/// <returns>焼いた波形</returns>
	AudioBuffer RenderAndRegister(const SoundDefinition& definition, const std::string& registerName = {});

	/// <summary>
	/// 焼き直しが要る状態にする
	/// </summary>
	void Invalidate(const std::string& name);

	/// <summary>全部の登録を忘れる（シーンをまたいで作り直したいとき用）</summary>
	void InvalidateAll();

}
