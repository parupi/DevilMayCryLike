#include "PlayerStateDodge.h"
#include "GameObject/Character/Player/Player.h"
#include "GameObject/Character/Player/Controller/PlayerInput.h"

namespace {
	// 空中回避・崖から出たときの落下加速度。他のステートと揃えてある
	constexpr float kGravity = -12.0f;
}

void PlayerStateDodge::Enter(Player& player) {
	PlayerDodgeRuntime& runtime = player.GetDodgeRuntime();

	// ジャスト回避から戻ってきた場合は方向も経過時間も引き継ぐ
	if (!runtime.resuming) {
		runtime.direction = player.CalcDodgeDirection();
		runtime.elapsed = 0.0f;
		runtime.justDodgeUsed = false;
		runtime.justDodgePending = false;

		player.FaceDirection(runtime.direction);
		player.OnDodgeStart();
	}
	runtime.resuming = false;

	player.GetAcceleration() = {0.0f, 0.0f, 0.0f};
}

void PlayerStateDodge::Update(Player& player, float deltaTime) {
	PlayerDodgeRuntime& runtime = player.GetDodgeRuntime();
	const PlayerDodgeParams& params = player.GetDodgeParams();

	runtime.elapsed += deltaTime;

	// 回避中は通常の移動入力で方向を変えない
	// 「入力した方向へ素早く移動する」明確なアクションとして扱うため
	Vector3& velocity = player.GetVelocity();
	const float fallSpeed = velocity.y;
	velocity = runtime.direction * params.dodgeSpeed;

	// 崖から出た場合だけ落下させる。接地している間は縦速度を殺しておく
	if (player.GetOnGround()) {
		velocity.y = 0.0f;
		player.GetAcceleration().y = 0.0f;
	} else {
		velocity.y = fallSpeed;
		player.GetAcceleration().y = kGravity;
	}

	// 被弾側(Player::TakeDamage)が立てた印を拾う。ダメージより先に判定する
	if (runtime.justDodgePending) {
		player.ChangeState("JustDodge");
		return;
	}

	// 回避時間を使い切ったらダッシュへ。空中ではダッシュせず、そのまま落ちる
	if (runtime.elapsed >= params.dodgeDuration) {
		player.ChangeState(player.GetOnGround() ? "Dash" : "Air");
		return;
	}
}

void PlayerStateDodge::Exit(Player&) {
	// 速度は次のステートが引き継ぐので触らない
}

void PlayerStateDodge::ExecuteCommand(Player&, const PlayerCommand&) {
	// 回避中は他の行動を受け付けない
}
