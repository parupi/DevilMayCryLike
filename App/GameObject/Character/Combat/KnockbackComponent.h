#pragma once
#include "Math/Vector3.h"
#include "GameObject/Character/CharacterStructs.h"

/// <summary>
/// ノックバックの速度・減衰・時間だけを持つ部品
/// </summary>
class KnockbackComponent {
public:
	/// <summary>
	/// 種類ごとの既定のノックバック時間[秒]
	/// </summary>
	static float DefaultDuration(ReactionType type);

	// 開始・追撃

	/// <summary>
	/// ノックバックを開始する
	/// </summary>
	/// <param name="inheritVelocity">引き継ぐ元の速度</param>
	void Begin(const KnockbackData& data, const Vector3& direction, const Vector3& inheritVelocity = {});

	/// <summary>
	/// ノックバック中にもう一度攻撃を受けたときの合成
	/// </summary>
	void AddHit(const KnockbackData& data, const Vector3& direction);

	// 更新

	/// <summary>
	/// 速度を1フレーム進める(gravity は負の値を渡す)
	/// </summary>
	void Update(float deltaTime, float gravity);

	/// <summary>接地状態を教える</summary>
	void SetGrounded(bool grounded) { grounded_ = grounded; }

	/// <summary>ノックバックを打ち切って速度を捨てる</summary>
	void Stop();

	/// <summary>
	/// 着地したときに呼ぶ
	/// </summary>
	void OnLand(float keepRatio = 0.3f);

	/// <summary>
	/// 壁・移動範囲の境界に当たったときに呼ぶ
	/// </summary>
	/// <returns>実際に速度を削ったか</returns>
	bool CancelOutward(const Vector3& inwardNormal);

	// 取得

	bool IsActive() const { return active_; }

	/// <summary>ノックバックで宙に浮いている最中か</summary>
	bool IsAirborne() const {
		return active_ && data_.type != ReactionType::HitStun && !grounded_;
	}

	/// <summary>
	/// 水平の減衰が終わっているか
	/// </summary>
	bool IsHorizontalFinished() const { return !active_ || elapsed_ >= Duration(); }

	/// <summary>
	/// のけぞりで動けない時間が残っているか
	/// </summary>
	bool IsStunned() const { return stunRemain_ > 0.0f; }
	float GetStunRemain() const { return stunRemain_; }

	const Vector3& GetVelocity() const { return velocity_; }
	const KnockbackData& GetData() const { return data_; }
	ReactionType GetType() const { return data_.type; }
	float GetStunTime() const { return data_.stunTime; }
	float GetTorque() const { return data_.torque; }
	float GetElapsed() const { return elapsed_; }
	float Duration() const;

private:
	/// <summary>水平方向の減衰率[0,1]</summary>
	float Falloff() const;
	/// <summary>実際に与える上方向の強さ</summary>
	float VerticalPower() const;
	/// <summary>初速を maxSpeed で頭打ちにする</summary>
	void ClampSpeed();
	/// <summary>y を落として正規化する。長さが取れないときは false</summary>
	static bool HorizontalUnit(const Vector3& v, Vector3& out);

	KnockbackData data_{};

	Vector3 horizontalDir_{}; // 水平方向の向き（正規化済み）
	float horizontalSpeed_ = 0.0f; // 水平方向の初速[m/s]。減衰前の値
	Vector3 velocity_{}; // 現在のノックバック速度（水平の減衰後 + 垂直）

	float elapsed_ = 0.0f;
	// のけぞりの残り時間[秒]。速度が止まっても減り続けるので active_ とは独立に持つ
	float stunRemain_ = 0.0f;
	bool active_ = false;
	bool grounded_ = true;
};
