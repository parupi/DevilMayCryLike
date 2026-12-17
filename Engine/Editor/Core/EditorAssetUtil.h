#pragma once
#ifdef _DEBUG

#include <string>
#include <vector>

class BaseModel;

/// <summary>
/// エディタからアセットを扱う関数(ディスクの走査は重いので呼ぶ側でキャッシュすること)
/// </summary>
namespace Editor {

	/// <summary>
	/// 読み込めるモデル名を返す
	/// </summary>
	std::vector<std::string> ScanModelFolders();

	/// <summary>
	/// ScanModelFolders() の結果をキャッシュして返す
	/// </summary>
	const std::vector<std::string>& CachedModelFolders(bool rescan = false);

	/// <summary>
	/// 読み込み済みモデルの登録名を逆引きする(見つからなければ空文字)
	/// </summary>
	std::string FindLoadedModelName(const BaseModel* model);

}

#endif // _DEBUG
