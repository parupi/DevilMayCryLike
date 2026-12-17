#pragma once
#include <Windows.h>
#include <string>
class WindowManager {
public:
	// クライアント領域（＝OSウィンドウ／バックバッファ）のサイズ
	static const uint32_t kClientWidth = 1920;
	static const uint32_t kClientHeight = 1080;

	// ゲーム画面の描画解像度(UIはこの座標前提なので変えないこと)
	static const uint32_t kGameWidth = 1280;
	static const uint32_t kGameHeight = 720;

public: // 静的メンバ変数

	/// <summary>
	/// ウィンドウプロシージャ
	/// </summary>
	/// <param name="hwnd">ウィンドウハンドル</param>
	/// <param name="msg">メッセージ番号</param>
	/// <param name="wparam">メッセージ情報1</param>
	/// <param name="lparam">メッセージ情報2</param>
	/// <returns>成否</returns>
	static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

public: // メンバ変数
	// 初期化
	void Initialize();
	// メッセージの処理
	bool ProcessMessage();
	// 終了
	void Finalize();

	/// <summary>
	/// 通常ウィンドウと全画面を切り替える
	/// </summary>
	void ToggleFullscreen();
	bool IsFullscreen() const { return isFullscreen_; }

	/// <summary>
	/// アプリの終了を要求する
	/// </summary>
	static void RequestQuit() { quitRequested_ = true; }
	static bool IsQuitRequested() { return quitRequested_; }

	// getter
	HWND GetHwnd() const { return hwnd_; }
	HINSTANCE GetHInstance() const { return wndClass_.hInstance; }
private:
	// Window関連
	HWND hwnd_ = nullptr; // ウィンドウハンドル
	WNDCLASS wndClass_{}; // ウィンドウクラス
	MSG msg_{};

	// 全画面中か
	bool isFullscreen_ = false;
	// 全画面にする直前の位置とサイズ。戻すときに使う
	WINDOWPLACEMENT windowedPlacement_{sizeof(WINDOWPLACEMENT)};

	// WindowProcはstaticなのでインスタンスへ辿るために持っておく。ウィンドウは1つだけ
	static inline WindowManager* instance_ = nullptr;

	// ゲーム側から終了を要求されたか
	static inline bool quitRequested_ = false;
};

