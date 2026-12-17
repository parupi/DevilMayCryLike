#pragma once
#ifdef _DEBUG

#include <imgui/imgui.h>
#include <string>
#include <vector>

/// <summary>
/// エディタウィンドウの一元管理(Begin() が false のときは End() を呼ばないこと)
/// </summary>
namespace EditorWindow {

	/// <summary>
	/// Windowメニューのサブメニュー名
	/// </summary>
	namespace Category {
		inline constexpr const char* kGame = "Game";
		inline constexpr const char* kCharacter = "Character";
		inline constexpr const char* kWorld = "World";
		inline constexpr const char* kCamera = "Camera";
		inline constexpr const char* kVFX = "VFX / Particle";
		inline constexpr const char* kLighting = "Lighting";
		inline constexpr const char* kPostEffect = "PostEffect";
		inline constexpr const char* kScore = "Score";
		inline constexpr const char* kEngine = "Engine";
		inline constexpr const char* kMisc = "Misc";
	}

	/// <summary>
	/// そのウィンドウがエンジン由来かゲーム由来か
	/// </summary>
	enum class Origin {
		Engine, // Engine/Editor/Windows/ 由来
		App, // App/Editor/Windows/ 由来
	};

	/// <summary>これから呼ぶ drawer の出所を宣言する</summary>
	void SetCurrentOrigin(Origin origin);

	/// <summary>
	/// ウィンドウを開始する
	/// </summary>
	/// <param name="name">ImGuiのウィンドウ名</param>
	/// <param name="category">Windowメニューでの分類</param>
	/// <param name="flags">ImGui::Begin に渡すフラグ</param>
	/// <param name="defaultVisible">初回起動時に開いておくか</param>
	/// <returns>true のときだけ End() を呼ぶこと</returns>
	bool Begin(const char* name, const char* category, ImGuiWindowFlags flags = 0, bool defaultVisible = true);

	/// <summary>Begin() が true を返したときだけ呼ぶ</summary>
	void End();

	/// <summary>
	/// 表示フラグだけを登録／取得する
	/// </summary>
	bool* GetVisibleFlag(const char* name, const char* category, bool defaultVisible = true);

	/// <summary>そのウィンドウが表示状態か</summary>
	bool IsVisible(const char* name);
	/// <summary>表示状態を設定する（未登録なら登録される）</summary>
	void SetVisible(const char* name, bool visible);

	/// <summary>ImGuiのフレーム先頭で呼ぶ</summary>
	void NewFrame();

	/// <summary>"Window" メニューの中身を描く</summary>
	void DrawWindowMenu();

	/// <summary>Ctrl+P のクイックオープン</summary>
	void DrawQuickOpen();

	/// <summary>登録済みの全ウィンドウの表示／非表示をまとめて切り替える</summary>
	void SetAllVisible(bool visible);

	/// <summary>保存された表示状態を読み込む。ImGuiの初期化直後に一度だけ呼ぶ</summary>
	void LoadSettings();
	/// <summary>現在の表示状態を保存する</summary>
	void SaveSettings();

	/// <summary>登録済みウィンドウ名の一覧（レイアウトプリセットなどが使う）</summary>
	std::vector<std::string> GetAllWindowNames();

}

#endif // _DEBUG
