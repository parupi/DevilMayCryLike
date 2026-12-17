#pragma once
#ifdef _DEBUG

#include <imgui/imgui.h>
#include <string>
#include <vector>

namespace Editor {

	/// <summary>
	/// ドッキングレイアウトのプリセット(ウィンドウ名は Begin に渡す名前と一致させること)
	/// </summary>
	struct LayoutPreset {
		std::string name;
		std::vector<std::string> center;
		std::vector<std::string> left;
		std::vector<std::string> right;
		std::vector<std::string> bottom;
		float leftRatio = 0.20f;
		float rightRatio = 0.22f;
		float bottomRatio = 0.26f;
	};

	/// <summary>
	/// レイアウトプリセットを追加する
	/// </summary>
	void AddLayoutPreset(LayoutPreset preset);

}

/// <summary>プリセットの適用</summary>
namespace EditorLayout {

	/// <summary>エンジン標準のプリセットを登録する</summary>
	void RegisterBuiltinPresets();

	/// <summary>次のフレームでプリセットを適用するよう予約する</summary>
	void RequestPreset(int index);

	/// <summary>
	/// 予約されたプリセットがあれば適用する(DockSpace を作った直後に呼ぶこと)
	/// </summary>
	void ApplyPendingPreset(ImGuiID dockspaceId);

	/// <summary>"Layout" メニューの中身を描く</summary>
	void DrawMenu();

}

#endif // _DEBUG
