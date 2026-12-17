#pragma once
#ifdef _DEBUG

class Player;
class GameCamera;

/// <summary>
/// アプリ側のエディタ
/// Engine/Editor/ 配下と同名のファイルをこのフォルダに置かないこと(先に Engine 側が引かれる)
/// </summary>
namespace AppEditor {

	/// <summary>
	/// エディタへの登録をまとめて行う(Editor::SetContext() より後に一度だけ呼ぶ)
	/// </summary>
	void Register();

	// 編集対象の取得(毎フレーム引き直す)

	/// <summary>現在のシーンにいる Player。いなければ nullptr</summary>
	Player* FindPlayer();

	/// <summary>GameCamera を取得</summary>
	GameCamera* FindGameCamera();

}

#endif // _DEBUG
