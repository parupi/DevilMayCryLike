#pragma once
#include <random>
#include "Math/Vector3.h"
#include "Math/Matrix4x4.h"

/// <summary>
/// 方向付き発生・向き付けで使う幾何計算
/// </summary>
namespace ParticleMath {

	/// <summary>
	/// axis と直交する正規直交基底を作る(axis は正規化済みであること)
	/// </summary>
	void BuildBasis(const Vector3& axis, Vector3& outRight, Vector3& outUp);

	/// <summary>
	/// axis を軸としたコーン内でランダムな単位ベクトルを返す
	/// </summary>
	/// <param name="axis">コーンの軸(正規化済みであること)</param>
	/// <param name="spreadDegrees">コーンの半角[度]</param>
	Vector3 RandomDirectionInCone(const Vector3& axis, float spreadDegrees, std::mt19937& rng);

	/// <summary>
	/// メッシュの基準軸を dir に向ける回転行列を作る
	/// </summary>
	/// <param name="dir">向けたい方向</param>
	/// <param name="baseAxisIsY">true = 基準軸が +Y / false = 基準軸が +Z</param>
	Matrix4x4 MakeDirectionMatrix(const Vector3& dir, bool baseAxisIsY);

	/// <summary>
	/// 指定した軸まわりだけ回ってカメラを向くビルボード行列を作る
	/// </summary>
	/// <param name="toCamera">パーティクル → カメラ のベクトル</param>
	/// <param name="axis">回転軸(正規化済みであること)</param>
	/// <returns>向きが決まらなければ単位行列</returns>
	Matrix4x4 MakeAxisBillboardMatrix(const Vector3& toCamera, const Vector3& axis);

	/// <summary>
	/// 進行方向に軸を合わせつつ面をカメラへ向けるビルボード行列を作る
	/// </summary>
	/// <param name="velocity">パーティクルの速度</param>
	/// <param name="toCamera">パーティクル → カメラ のベクトル</param>
	/// <param name="outMatrix">成功時のみ書き込まれる</param>
	/// <returns>向きが決まらなければ false</returns>
	bool TryMakeVelocityBillboardMatrix(const Vector3& velocity, const Vector3& toCamera, Matrix4x4& outMatrix);

}
