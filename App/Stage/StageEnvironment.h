#pragma once
#include <string>

/// <summary>
/// ステージの雰囲気を RenderEnvironment と SkySystem へ流し込む
/// </summary>
namespace StageEnvironment {

	/// <summary>シーン開始時に呼ぶ</summary>
	void Apply(const std::string& environmentName);

	/// <summary>毎フレーム呼ぶ</summary>
	void Update(float battleBlend = 0.0f);

	/// <summary>シーン終了時に呼ぶ</summary>
	void Clear();

	/// <summary>松明の揺らぎの強さの倍率</summary>
	float GetTorchFlickerScale();

	/// <summary>環境パーティクルの発生頻度の倍率</summary>
	float GetParticleSpawnRate();

	/// <summary>プレイヤーのまわりを漂う埃の設定</summary>
	struct DustSettings {
		bool enabled = false;
		float perSecond = 0.0f; // 1秒に出す粒数
		float radius = 9.0f; // プレイヤーから水平にこの距離の中に出す[m]
		float heightMin = -1.0f; // プレイヤーの位置からの高さの範囲[m]
		float heightMax = 5.0f;
		float towardCamera = 0.5f; // 撒く中心をカメラへ寄せる割合
		float conePerSecond = 0.0f; // スポットライト1本あたり1秒に撒く粒数
		float coneStart = 0.45f; // 円錐のどこから撒くか（光源からの距離 / 届く距離）
		float coneEnd = 0.95f; // どこまで撒くか
	};
	const DustSettings& GetDustSettings();

	/// <summary>天井から落ちる水滴の設定（CaveDripEmitter が読む）</summary>
	struct DripSettings {
		bool enabled = false;
		float perSecond = 0.0f; // 1秒に落とす平均の数
		float radius = 18.0f; // 水滴を落とす範囲[m]
		float ceilingHeight = 3.6f; // 水滴が出る高さ
		float floorHeight = -5.05f; // 床の上面。ここで波紋が出る
		float volume = 0.5f; // 着地の音量
	};
	const DripSettings& GetDripSettings();

}
