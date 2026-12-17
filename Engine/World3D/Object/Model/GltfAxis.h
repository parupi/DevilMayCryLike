#pragma once
#include <assimp/types.h>
#include <Math/Vector3.h>
#include <Math/Quaternion.h>

/// <summary>
/// gltf からこのエンジンへ持ってくるときの軸変換(頂点・階層・アニメはすべてこれを通すこと)
/// </summary>
namespace GltfAxis {

	// 位置・法線は X を反転する
	inline Vector3 Position(const aiVector3D& v) { return {-v.x, v.y, v.z}; }
	inline Vector3 Normal(const aiVector3D& v) { return {-v.x, v.y, v.z}; }
	// スケールは軸の入れ替えが無いのでそのまま
	inline Vector3 Scale(const aiVector3D& v) { return {v.x, v.y, v.z}; }
	// X を反転した結果、回転方向が逆になるので Y/Z 軸も反転する
	inline Quaternion Rotation(const aiQuaternion& q) { return {q.x, -q.y, -q.z, q.w}; }

}
