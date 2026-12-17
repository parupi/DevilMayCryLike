#pragma once
#ifdef _DEBUG

#include <imgui/imgui.h>

/// <summary>
/// F9 で切り替える自由飛行のデバッグカメラ(cameras_ に入れるとシーン切替で消えるのでポインタだけ渡す)
/// </summary>
namespace EditorCamera {

	/// <summary>デバッグカメラに切り替わっているか</summary>
	bool IsActive();

	/// <summary>デバッグカメラの ON / OFF</summary>
	void SetActive(bool active);

	/// <summary>ON / OFF を反転する（F9）</summary>
	void Toggle();

	/// <summary>今マウスを掴んで飛行操作中か</summary>
	bool IsFlying();

	/// <summary>
	/// 入力を読んでカメラを動かす(CameraManager::Update() より前に毎フレーム呼ぶこと)
	/// </summary>
	/// <param name="gameViewHovered">ゲームビューの上にカーソルが乗っているか</param>
	void Update(bool gameViewHovered);

	/// <summary>ゲームビューの隅に状態を出す。ImGui::Image の後で呼ぶ</summary>
	void DrawBadge(const ImVec2& imagePos, const ImVec2& imageSize);

	/// <summary>Camera ウィンドウに出す設定UI</summary>
	void DrawSettings();

	/// <summary>割り込みを外してカメラを捨てる</summary>
	void Finalize();

	void LoadSettings();
	void SaveSettings();

}

#endif // _DEBUG
