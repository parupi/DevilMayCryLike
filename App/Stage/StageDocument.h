#pragma once
#include <string>
#include <vector>

/// <summary>
/// いまどのステージを編集・再生しているかを保持する
/// </summary>
namespace StageDocument {

	// ステージデータの置き場と拡張子
	constexpr const char* kDirectory = "Resource/Stage";
	constexpr const char* kExtension = ".json";

	/// <summary>現在のステージのパス</summary>
	const std::string& GetPath();
	void SetPath(const std::string& path);

	/// <summary>現在のステージのファイル名（拡張子なし）</summary>
	std::string GetName();

	/// <summary>"Stage2" → "Resource/Stage/Stage2.json"</summary>
	std::string MakePath(const std::string& name);

	/// <summary>Resource/Stage にある .json のファイル名を取得</summary>
	std::vector<std::string> ListNames();

	/// <summary>
	/// ファイル名として使えるか
	/// </summary>
	bool IsValidName(const std::string& name);

	/// <summary>その名前のステージが既にあるか</summary>
	bool Exists(const std::string& name);

	/// <summary>
	/// 現在のステージの雰囲気の名前(保存時に書き戻すので覚えておく)
	/// </summary>
	const std::string& GetEnvironment();
	void SetEnvironment(const std::string& environment);

}
