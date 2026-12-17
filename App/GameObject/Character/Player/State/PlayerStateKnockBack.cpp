#include "PlayerStateKnockBack.h"
#include "GameObject/Character/Player/Player.h"
#include "GameObject/Character/CharacterStructs.h"
#include "Math/Vector3.h"
#include "Audio/GameSoundLibrary.h"
#include "Audio/SoundManager.h"

void PlayerStateKnockBack::Enter(Player& player) {
	timer_ = 0.0f;

	// 軽被弾／強被弾で拘束の長さを変える
	const float stunTime = player.GetKnockback().GetStunTime();
	maxDuration_ = player.IsHeavyHit() ? kHeavyMaxDuration : kLightMaxDuration;
	// 攻撃側が stunTime を指定していればそれを尊重するが、上限は超えさせない
	if (stunTime > 0.0f && stunTime < maxDuration_) {
		maxDuration_ = stunTime;
	}

	// 移動の速度と加速度を捨てる(落下はノックバック側が見る)
	player.GetVelocity() = {};
	player.GetAcceleration() = {};
}

void PlayerStateKnockBack::Update(Player& player, float deltaTime) {
	timer_ += deltaTime;

	// 着地したか上限時間に達したら操作を返す
	const bool landed = player.GetOnGround() && timer_ >= kMinDuration;
	if (landed || timer_ >= maxDuration_) {
		// 吹き飛ばされて落ちた着地。被弾音と重なるので控えめに鳴らす
		if (landed) {
			SoundManager::GetInstance().PlaySE(GameSound::kPlayerLand, 0.45f);
		}
		player.GetAcceleration() = {};
		player.ChangeState("Idle");
	}
}

void PlayerStateKnockBack::Exit(Player& player) {
	player.GetAcceleration() = {0.0f, 0.0f, 0.0f};
}
