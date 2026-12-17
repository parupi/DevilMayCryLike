#include "WallTorch.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <string>

#include "Graphics/Rendering/Particle/ParticleManager.h"
#include "Audio/GameSoundLibrary.h"
#include "Audio/SoundManager.h"
#include "Math/MathUtils.h"
#include "Utility/Logger.h"
#include "World3D/Camera/BaseCamera.h"
#include "World3D/Light/DynamicPointLight.h"
#include "World3D/Object/Object3dManager.h"
#include "Stage/StageEnvironment.h"

namespace {

	/// <summary>
	/// -1〜1 のゆらぎ
	/// </summary>
	float FlickerNoise(float t) {
		return std::sin(t * 11.3f) * 0.50f + std::sin(t * 19.7f + 1.7f) * 0.32f + std::sin(t * 31.1f + 4.2f) * 0.18f;
	}

}

WallTorch::WallTorch(std::string objectName) : Prop(std::move(objectName)) {
	// 置いただけで灯るように既定値を入れておく
	SetLight(kDefaultLightColor, kDefaultTipOffset, kDefaultIntensity, kDefaultRadius, kDefaultDecay);
}

void WallTorch::Initialize() {
	// モデル未指定ならトーチのモデルにする(Prop::Initialize() より先に入れること)
	if (GetModelName().empty()) {
		SetModelName(kModelName);
	}

	// モデル・コライダー・ポイントライトの生成は Prop に任せる
	Prop::Initialize();
	// 松明の光は空気中で散らせる（洞窟の雰囲気で volumetric が有効なときだけ見える）
	if (DynamicPointLight* light = GetLight()) {
		light->SetVolumetricScale(1.0f);
		// 松明のまわりの埃（LitByLights のパーティクル）を暖色に照らす
		light->SetParticleLightingScale(1.0f);
	}

	EnsureFireVFXLoaded();
	const auto& groups = ParticleManager::GetInstance().GetParticleGroups();
	canEmitEmber_ = groups.contains(kEmberParticle);
	canEmitSmoke_ = groups.contains(kSmokeParticle);
	canEmitMote_ = groups.contains(kMoteParticle);

	// トーチごとにゆらぎと発生の位相をずらす
	// 揃っていると隣り合ったトーチが同じ瞬間に瞬いて機械仕掛けに見える
	const float phase = static_cast<float>(std::hash<std::string>{}(name_) % 997) * 0.01f;
	flickerTime_ = phase;
	flameTimer_ = std::fmod(phase, kFlameInterval);
	emberTimer_ = std::fmod(phase, kEmberInterval);
	smokeTimer_ = std::fmod(phase, kSmokeInterval);
	moteTimer_ = std::fmod(phase, kMoteInterval);
}

WallTorch::~WallTorch() {
	// ステージを作り直しても炎の音が残らないようにする
	StopCrackle();
}

void WallTorch::StopCrackle() {
	if (crackleVoice_ < 0) { return; }
	SoundManager::GetInstance().StopSE(crackleVoice_);
	crackleVoice_ = -1;
}

void WallTorch::Update(float deltaTime) {
	// ライトをトランスフォームへ追従させる（Prop の仕事）
	Prop::Update(deltaTime);

	if (!isLit_) {
		StopCrackle();
		return;
	}

	// 読み込み直後などの大きな飛びで、たまったぶんの炎が一度に噴き出さないようにする
	const float dt = std::clamp(deltaTime, 0.0f, 0.1f);
	flickerTime_ += dt * kFlickerSpeed;

	const Vector3 tip = GetTipWorldPos();

	// ライトのゆらぎ
	if (DynamicPointLight* light = GetLight()) {
		// 揺れ幅
		const float flickerScale = StageEnvironment::GetTorchFlickerScale();
		light->SetIntensity(GetLightIntensity() * (1.0f + FlickerNoise(flickerTime_) * kFlickerAmount * flickerScale));
		// 光源自体もわずかに揺らす。壁に落ちる影が動いて「燃えている」感じが出る
		const float shake = kFlickerShake * flickerScale;
		light->SetPosition(tip + Vector3{
			FlickerNoise(flickerTime_ * 0.7f + 3.1f) * shake,
			FlickerNoise(flickerTime_ * 0.9f + 8.4f) * shake,
			FlickerNoise(flickerTime_ * 0.8f + 5.6f) * shake });
	}

	// パチパチという音(位置つきなので毎フレーム計算し直す)
	if (crackleVoice_ < 0) {
		SEPlayParams crackle;
		crackle.name = GameSound::kTorchCrackle;
		crackle.volume = 0.0f; // 実際の音量は直後の UpdateSE3D が決める
		crackle.loop = true;
		crackleVoice_ = SoundManager::GetInstance().PlaySE(crackle);
	}
	if (!SoundManager::GetInstance().UpdateSE3D(crackleVoice_, tip, kCrackleVolume)) {
		// 優先度の取り合いで席を奪われた。次のフレームに取り直す
		crackleVoice_ = -1;
	}

	// 炎のパーティクル(遠くのトーチは撒かない)
	if (!IsWithinEmitDistance(tip)) {
		return;
	}

	ParticleManager& particles = ParticleManager::GetInstance();

	// 炎本体は VFX のエミッター経由。1回あたりの粒数は .vfx.json 側で調整できる
	flameTimer_ += dt;
	while (flameTimer_ >= kFlameInterval) {
		flameTimer_ -= kFlameInterval;
		particles.PlayVFX(kVfxName, tip);
	}

	// 火の粉は自前の間隔で撒く
	if (canEmitEmber_) {
		emberTimer_ += dt;
		while (emberTimer_ >= kEmberInterval) {
			emberTimer_ -= kEmberInterval;
			particles.Emit(kEmberParticle, tip, 1);
		}
	}

	// 煙と、明かりの中を漂う埃
	const float spawnRate = StageEnvironment::GetParticleSpawnRate();
	if (spawnRate <= 0.0f) {
		return;
	}
	if (canEmitSmoke_) {
		smokeTimer_ += dt * spawnRate;
		while (smokeTimer_ >= kSmokeInterval) {
			smokeTimer_ -= kSmokeInterval;
			particles.Emit(kSmokeParticle, tip, 1);
		}
	}
	if (canEmitMote_) {
		moteTimer_ += dt * spawnRate;
		while (moteTimer_ >= kMoteInterval) {
			moteTimer_ -= kMoteInterval;
			particles.Emit(kMoteParticle, tip, 1);
		}
	}
}

void WallTorch::SetLit(bool lit) {
	isLit_ = lit;

	// ライトは無効化するだけにする(SetLightEnabled(false) だと保存時に設定ごと消える)
	if (DynamicPointLight* light = GetLight()) {
		light->SetEnabled(lit);
		if (!lit) {
			light->SetIntensity(0.0f);
		}
		// 点け直したときの明るさは次の Update() のゆらぎが入れる
	}
}

Vector3 WallTorch::GetTipWorldPos() {
	// オフセットはワールド行列に通すので、トーチを回しても縮めても穂先に付いてくる
	return Transform(GetLightOffset(), GetWorldTransform()->GetMatWorld());
}

void WallTorch::EnsureFireVFXLoaded() {
	ParticleManager& particles = ParticleManager::GetInstance();

	// パーティクルグループは未登録のときだけ読む
	if (particles.GetParticleGroups().contains(kFlameParticle)) {
		return;
	}

	if (!particles.LoadVFX(kVfxName)) {
		Logger::Log("WallTorch: Resource/VFX/TorchFire.vfx.json を読み込めませんでした（炎が出ません）");
	}
}

bool WallTorch::IsWithinEmitDistance(const Vector3& position) {
	BaseCamera* camera = Object3dManager::GetInstance().GetDefaultCamera();
	if (!camera) {
		return true;
	}
	return Length(camera->GetTranslate() - position) <= kEmitDistance;
}
