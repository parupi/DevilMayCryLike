#pragma once
#include <string>
#include <vector>
#include <Stage/SceneLoader.h>

class Object3d;

/// <summary>
/// 現在シーンにあるオブジェクトをステージデータへ書き出す
/// </summary>
class SceneSaver {
public:
	/// <summary>現在シーンを path へ保存する</summary>
	static bool Save(const std::string& path);

	/// <summary>現在シーンをステージデータに変換する（保存せずに中身を見たいとき用）</summary>
	static std::vector<SceneObject> Capture();

private:
	static SceneObject CaptureObject(Object3d* object);
};
