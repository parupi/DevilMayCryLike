#pragma once
#ifdef _DEBUG

#include "Math/Matrix4x4.h"
#include "Math/Vector3.h"
#include <imgui/imgui.h>

/// <summary>
/// ゲームビューに重ねるための投影とレイの計算
/// </summary>
namespace EditorView {

	/// <summary>アクティブカメラと、画像がスクリーンのどこに出ているかの組</summary>
	struct Context {
		Matrix4x4 viewProjection;
		Matrix4x4 inverseViewProjection;
		Vector3 cameraPosition{};
		Vector3 cameraRight{};
		Vector3 cameraUp{};
		Vector3 cameraForward{};
		ImVec2 imagePos{}; // 画像の左上のスクリーン座標
		ImVec2 imageSize{}; // 画像の表示サイズ
	};

	/// <summary>
	/// アクティブカメラから Context を組む
	/// </summary>
	bool Build(Context& out, const ImVec2& imagePos, const ImVec2& imageSize);

	/// <summary>ワールド座標を画像上のスクリーン座標へ</summary>
	bool WorldToScreen(const Context& view, const Vector3& world, ImVec2& outScreen);

	/// <summary>
	/// スクリーン座標からワールドのレイを作る
	/// </summary>
	void ScreenToRay(const Context& view, const ImVec2& screen, Vector3& outOrigin, Vector3& outDirection);

	/// <summary>ゼロ割りしない正規化</summary>
	Vector3 SafeNormalize(const Vector3& v, const Vector3& fallback);

	/// <summary>その点が画像の矩形の中にあるか</summary>
	bool IsInsideImage(const Context& view, const ImVec2& screen);

}

#endif // _DEBUG
