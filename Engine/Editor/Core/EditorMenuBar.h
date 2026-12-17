#pragma once
#ifdef _DEBUG

/// <summary>
/// 画面左上のメニューバー
/// </summary>
namespace EditorMenuBar {

	/// <summary>
	/// メニューバーを描く(DockSpace を作った後に呼ぶこと)
	/// </summary>
	void Draw();

	/// <summary>画面右下に数秒だけ出る通知</summary>
	void ShowToast(const char* format, ...);

}

#endif // _DEBUG
