#pragma once
#include <string>
#include "Math/Vector2.h"
#include "Math/Vector3.h"

class Enemy;

/// <summary>
/// ボスの演出で共通に使う関数
/// </summary>
namespace BossVfxUtil {

	/// <summary>
	/// ジョイントのワールド座標を取る(ポーズ更新より後に呼ぶこと)
	/// </summary>
	/// <param name="rendererName">スキンモデルのレンダラー名</param>
	bool TryGetJointWorldPosition(Enemy& enemy, const std::string& rendererName, const char* jointName, Vector3& outPosition);

	/// <summary>ジョイントのワールド座標</summary>
	Vector3 GetJointWorldPositionOr(Enemy& enemy, const std::string& rendererName, const char* jointName, const Vector3& fallback);

	/// <summary>ワールド座標を画面のUVへ</summary>
	bool ToScreenUV(const Vector3& worldPosition, Vector2& outUV);

	/// <summary>
	/// ワールド座標と半径を画面のUVと太さへ変換する(カメラの後ろなら false)
	/// </summary>
	bool ProjectToScreen(const Vector3& worldPosition, float worldRadius, Vector2& outUV, float& outRadius);

	/// <summary>カメラを揺らす（ゲームカメラでなければ何もしない）</summary>
	void AddCameraShake(float trauma);

	/// <summary>画角を一瞬広げる（ゲームカメラでなければ何もしない）</summary>
	void AddCameraFovPunch(float add);

}
