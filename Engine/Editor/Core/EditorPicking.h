#pragma once
#ifdef _DEBUG

#include "Math/Vector3.h"
#include <imgui/imgui.h>

class Object3d;

/// <summary>
/// ゲームビューをクリックしてオブジェクトを選ぶ
/// </summary>
namespace EditorPicking {

	/// <summary>クリックで選択できるか</summary>
	bool IsEnabled();
	void SetEnabled(bool enabled);

	/// <summary>選択中のオブジェクトを枠で囲うか</summary>
	bool IsOutlineEnabled();
	void SetOutlineEnabled(bool enabled);

	/// <summary>
	/// レイと交差する一番手前のオブジェクトを返す
	/// </summary>
	Object3d* Raycast(const Vector3& rayOrigin, const Vector3& rayDirection, float* outDistance = nullptr);

	/// <summary>
	/// クリックを処理して選択中のオブジェクトを枠で囲う
	/// </summary>
	void HandleGameView(const ImVec2& imagePos, const ImVec2& imageSize);

	/// <summary>Gizmoメニューの中の「クリック選択」の部分を描く</summary>
	void DrawMenu();

	/// <summary>焼いたメッシュのキャッシュを捨てる</summary>
	void ClearCache();

	void LoadSettings();
	void SaveSettings();

}

#endif // _DEBUG
