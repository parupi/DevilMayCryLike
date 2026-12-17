#pragma once
#ifdef _DEBUG

#include <optional>
#include <string>
#include "Math/Vector3.h"

class Object3d;

namespace Editor {

	/// <summary>
	/// シーン内の Object3d 一覧
	/// </summary>
	void DrawHierarchyWindow();

	/// <summary>
	/// 空の Object3d を作る(名前が使われていたら連番を足す)
	/// </summary>
	Object3d* CreateEmptyObject(const std::string& desiredName);

	/// <summary>
	/// モデル付きの Object3d を作る
	/// </summary>
	Object3d* CreateModelObject(const std::string& desiredName, const std::string& modelName);

	/// <summary>
	/// クラス名を指定して作る
	/// </summary>
	/// <param name="colliderHalfExtents">指定するとOBBコライダーを付ける</param>
	Object3d* CreateStageObject(const std::string& desiredName, const std::string& className, const std::string& modelName, const std::optional<Vector3>& colliderHalfExtents = std::nullopt);

}

#endif // _DEBUG
