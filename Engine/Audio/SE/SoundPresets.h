#pragma once
#include <functional>
#include <string>
#include <vector>

#include "SoundDefinition.h"

/// <summary>
/// 組み込みプリセット
/// </summary>
namespace SoundPresets {

	/// <summary>プリセット1つを作る関数</summary>
	using CreateFunc = std::function<SoundDefinition()>;

	/// <summary>
	/// ゲーム固有の SE をプリセット一覧へ足す
	/// </summary>
	void RegisterExternal(std::string name, std::string description, CreateFunc create);

	/// <summary>登録済みのゲーム固有プリセットを全部忘れる</summary>
	void ClearExternal();

	/// <summary>組み込み＋登録されたものの合計</summary>
	int Count();
	/// <summary>プリセット名（そのまま .sound のファイル名になる）</summary>
	const char* GetName(int index);
	/// <summary>そのプリセットが何の音か</summary>
	const char* GetDescription(int index);

	/// <summary>index 番のプリセットを作る</summary>
	SoundDefinition Create(int index);
	/// <summary>名前で作る</summary>
	bool CreateByName(const std::string& name, SoundDefinition& outDefinition);

	/// <summary>レイヤー1本だけを持つ最小の定義</summary>
	SoundDefinition CreateEmpty(const std::string& name);

	/// <summary>
	/// 全プリセットを書き出す
	/// </summary>
	/// <returns>書き出した数</returns>
	int ExportAll(bool overwrite);

}
