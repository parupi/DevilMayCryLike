#pragma once
#include <Math/Vector3.h>
#include <string>

class Enemy;

/// <summary>
/// 実行中に敵を1体作る
/// </summary>
namespace EnemySpawner {

	/// <summary>
	/// 敵を作って登録する(出現演出は呼んだ側で Enemy::Spawn() すること)
	/// </summary>
	/// <param name="className">Object3dFactory の登録キー</param>
	/// <param name="objectName">オブジェクト名</param>
	/// <param name="colliderHalfExtents">本体に付ける OBB コライダーの大きさ</param>
	/// <param name="scale">配置スケール</param>
	/// <returns>作った敵(敵クラスでなければ nullptr)</returns>
	Enemy* Spawn(const std::string& className, const std::string& objectName, const Vector3& position, const Vector3& colliderHalfExtents, float scale = 1.0f);

}
