#pragma once
#include <string>
#include <vector>
#include "Math/Vector2.h"
#include "Math/Vector3.h"
#include "Particle.h"
#include "ParticleCurves.h"
#include "World3D/Object/Renderer/PrimitiveType.h"

// 発生位置オフセットに対する放射方向の速度モード
enum class RadialMode {
	None = 0, // 通常
	Converge = 1, // 収束
	Diverge = 2, // 拡散
};

// ビルボードの種類
enum class BillboardType {
	Screen = 0, // 常にカメラの方を向く（従来の挙動）
	AxisY = 1, // Y軸周りだけ回る
	Velocity = 2, // 進行方向に軸を合わせて引き伸ばす。火花の尾を引く表現
};

struct ParticleParameters {
	Vector2 translateX;
	Vector2 translateY;
	Vector2 translateZ;
	Vector2 rotateX;
	Vector2 rotateY;
	Vector2 rotateZ;
	Vector2 scaleX;
	Vector2 scaleY;
	Vector2 scaleZ;
	Vector2 velocityX;
	Vector2 velocityY;
	Vector2 velocityZ;
	Vector2 lifeTime;
	Vector3 colorMin;
	Vector3 colorMax;
	bool isBillboard;

	// 回転の速さ[rad/s]
	Vector2 angularVelocityX;
	Vector2 angularVelocityY;
	Vector2 angularVelocityZ;
	int radialMode = 0; // RadialMode
	float radialSpeed = 1.0f; // Converge: 速度倍率 / Diverge: 外向き速度(m/s)

	// 簡易物理
	Vector3 gravity{0.0f, 0.0f, 0.0f}; // 毎秒加算される加速度[m/s^2]
	float drag = 1.0f; // 1秒あたりの速度維持率

	// 方向付き発生
	bool useDirectional = false;
	float speedMin = 0.0f;
	float speedMax = 0.0f;
	float spreadDegrees = 0.0f; // コーンの半角[度]。0=まっすぐ / 180=全方向
	bool orientToDirection = false; // メッシュ自体を方向に向ける

	// ビルボードの種類(描画時に毎フレーム読む)
	int billboardType = 0; // BillboardType
	float velocityStretch = 0.0f; // 速度1m/sあたり何倍に引き伸ばすか

	// テクスチャアニメーション
	int animColumns = 1;
	int animRows = 1;
	float animFps = 0.0f; // 0以下 = 寿命いっぱいでシートを1周させる
	bool animLoop = true; // 最後のコマまで行ったら先頭へ戻る

	// ノイズ
	bool noiseEnabled = false;
	Vector3 noiseTiling{1.0f, 1.0f, 0.0f}; // xy だけ使う。ノイズを何回繰り返すか
	Vector3 noiseScroll{0.0f, -1.0f, 0.0f}; // xy だけ使う。UV/秒
	float noiseDistortion = 0.0f; // UVをノイズで揺らす量
	float noiseColorBlend = 1.0f; // 0=本来のテクスチャの色 / 1=ノイズの色
	bool noiseGrayscale = false; // ノイズの色ではなく明るさだけを使う（煙向け）
	float noiseErosion = 0.0f; // 寿命の終わりへ向けて削れていく量
	float noiseErosionSoftness = 0.15f; // 削れる境目のぼかし幅
	float emissiveIntensity = 1.0f; // 色に掛ける明るさ

	// 描画順
	int sortOrder = 0;
	// グループ内の粒をカメラから遠い順に並べて描く。通常ブレンドの煙の前後崩れを防ぐ（加算には不要）
	bool sortByDepth = false;
	// ソフトパーティクル: 地面や壁との距離がこれ[m]より近い部分を薄くする。0=使わない
	float softDistance = 0.0f;

	// 粒ごとの透明度のばらつき
	float alphaMin = 0.0f;
	float alphaMax = 0.0f;
	float alphaPower = 1.0f;

	// カメラからの距離で薄くする ──（farFadeEnd が 0 以下なら使わない）
	float nearFadeStart = 0.0f; // これより近いと透明
	float nearFadeEnd = 0.0f; // ここから先は不透明
	float farFadeStart = 0.0f; // ここから薄くなり始め
	float farFadeEnd = 0.0f; // ここで透明

	// ゆっくり漂う動き ──（低周波の揺らぎで速度を少しずつ曲げる。0 で無効）
	float noiseMoveStrength = 0.0f; // 加速度の大きさ[m/s^2]
	float noiseMoveFrequency = 0.3f; // 揺らぎの細かさ（1mあたり・1秒あたり）

	// 光源に照らされる
	bool litByLights = false;
	Vector3 ambientDustColor{0.0f, 0.0f, 0.0f}; // 光が当たっていない所での明るさ（色に掛ける）
	float ambientVisibility = 1.0f; // 光が当たっていない所での透明度の倍率
	float lightResponse = 1.0f; // 光の強さで透明度がどれだけ上がるか
	float colorResponse = 1.0f; // 光源の色をどれだけ映すか（0=明るさだけ）

	// グループ全体に掛ける透明度の倍率。生きている粒にもすぐ効く（戦闘中に埃を薄くするのに使う）
	float groupAlphaScale = 1.0f;
};

struct ParticleGroup {
	std::vector<Particle> particles;
	ParticleParameters params;
	// 生成時に指定されたテクスチャ名
	std::string texturePath;
	// ノイズテクスチャ名。空なら ParticleManager の既定（FireNoise.jpg）を使う
	std::string noiseTexturePath;
	// 時間変化カーブ
	ParticleCurves curves;
	PrimitiveType shape = PrimitiveType::Plane;
};