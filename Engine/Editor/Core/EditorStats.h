#pragma once
#ifdef _DEBUG

/// <summary>
/// FPS・VRAM・RAM の計測と表示
/// </summary>
namespace EditorStats {

	/// <summary>毎フレーム先頭で呼ぶ</summary>
	void Update();

	/// <summary>メニューバー右端に出す1行サマリ</summary>
	void DrawMenuBarSummary();

	/// <summary>詳細ウィンドウ（フレームタイムのグラフなど）</summary>
	void DrawWindow();

	/// <summary>参照を解放する</summary>
	void Finalize();

}

#endif // _DEBUG
