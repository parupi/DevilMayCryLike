#pragma once
#include <Math/Vector3.h>
#include <string>
#include <vector>

/// <summary>
/// 遊べる敵の一覧(敵を増やしたらここと GameObjectRegister.cpp に足す)
/// </summary>
struct EnemyCatalogEntry {
	/// <summary>Object3dFactory の登録キー</summary>
	std::string className;
	/// <summary>メニューに出す名前</summary>
	std::string displayName;
	/// <summary>1行の説明</summary>
	std::string description;

	/// <summary>
	/// 本体コライダーの大きさ
	/// BossKnight は Initialize() でコライダーを参照するので、必ず Initialize() の前に付けること
	/// </summary>
	Vector3 colliderHalfExtents{1.0f, 1.0f, 1.0f};

	/// <summary>プレイヤーからどれだけ離して出すか（m）</summary>
	float spawnDistance = 8.0f;

	/// <summary>
	/// 配置スケール(本編ステージと同じにすること)
	/// </summary>
	float scale = 1.0f;
};

namespace EnemyCatalog {

	/// <summary>並び順がそのままメニューの並びになる</summary>
	const std::vector<EnemyCatalogEntry>& GetEntries();

	/// <summary>クラス名から引く。無ければ nullptr</summary>
	const EnemyCatalogEntry* Find(const std::string& className);

	/// <summary>既定で選ばれる敵のクラス名（一覧の先頭）</summary>
	const std::string& GetDefaultClassName();

}
