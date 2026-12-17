#include "GameScene.h"
#include "Graphics/Resource/TextureManager.h"
#include "Graphics/Rendering/Particle/ParticleManager.h"
#include "Debugger/ImGuiManager.h"
#include "Math/Quaternion.h"
#include "Math/Vector3.h"
#include "Math/Matrix4x4.h"
#include "World3D/Object/Model/ModelManager.h"
#include "World3D/Object/Renderer/RendererManager.h"
#include "World3D/Object/Renderer/ModelRenderer.h"
#include "World3D/Collider/CollisionManager.h"
#include "World3D/Object/Renderer/PrimitiveRenderer.h"
#include "Stage/SceneLoader.h"
#include "Stage/SceneBuilder.h"
#include "Stage/StageDocument.h"
#include "Stage/StageEnvironment.h"
#include "GameObject/Effect/CaveDustEmitter.h"
#include "Utility/TimeManager.h"
#include "Utility/Logger.h"
#include "Graphics/Rendering/Sky/SkySystem.h"
#include "GameObject/Event/EventManager.h"
#include "Scene/Transition/TransitionManager.h"
#include "Scene/Transition/SceneTransitionController.h"
#include "Graphics/Rendering/Sprite/SpriteManager.h"
#include "Scene/GameScene/State/GameSceneStatePlay.h"
#include "State/GameSceneStateMenu.h"
#include "State/GameSceneStateStart.h"
#include "State/GameSceneStateClear.h"
#include "State/GameSceneStateGameOver.h"
#include "State/GameSceneStateTrainingMenu.h"
#include <GameObject/Character/Enemy/Enemy.h>
#include <GameData/GameSession.h>
#include <GameData/GameSettings.h>
#include "GameObject/Effect/HitEffectSystem.h"
#include "GameObject/Effect/AttackTelegraph.h"
#include "World3D/Object/Object3dManager.h"
#include "Input/Input.h"
#include "Input/GamepadRumble.h"
#include "Audio/SoundManager.h"
#include "Audio/GameSoundLibrary.h"
#include <cmath>
#include <Utility/DeltaTime.h>

void GameScene::Initialize() {
	// 戦闘中に差し替えるBGMも先に読み込んでおく
	SoundManager::GetInstance().Preload("GamePlayBGM");
	SoundManager::GetInstance().Preload("BattleBGM");
	SoundManager::GetInstance().PlayBGM("GamePlayBGM", 1.5f);

	// 戦闘中に鳴る SE は先に合成しておく
	for (const char* name : {
		GameSound::kPlayerFootstep, GameSound::kPlayerJump, GameSound::kPlayerLand,
		GameSound::kPlayerDamage, GameSound::kPlayerDamageHeavy, GameSound::kPlayerLowHealth,
		GameSound::kPlayerDeath,
		GameSound::kSwordSlashHeavy, GameSound::kSwordStinger, GameSound::kSwordLaunch,
		GameSound::kSwordSlam, GameSound::kSwordCharge, GameSound::kSwordChargeReady,
		GameSound::kHitFlesh, GameSound::kHitBone, GameSound::kHitWood,
		GameSound::kHitArmor, GameSound::kHitHeavy, GameSound::kHitBlocked,
		GameSound::kAttackWarning, GameSound::kTorchCrackle, GameSound::kAmbienceDungeon, GameSound::kWaterDrip,
		}) {
		SoundManager::GetInstance().PreloadSE(name);
	}

	// ダンジョンの空気。ステージにいる間ずっと鳴らす（位置を持たない環境音）
	SEPlayParams ambience;
	ambience.name = GameSound::kAmbienceDungeon;
	ambience.volume = 0.5f;
	ambience.loop = true;
	ambienceVoice_ = SoundManager::GetInstance().PlaySE(ambience);

	// ステートの生成
	states_["Start"] = std::make_unique<GameSceneStateStart>();
	states_["Play"] = std::make_unique<GameSceneStatePlay>();
	states_["Menu"] = std::make_unique<GameSceneStateMenu>();
	states_["Clear"] = std::make_unique<GameSceneStateClear>();
	states_["GameOver"] = std::make_unique<GameSceneStateGameOver>();
	if (IsTrainingMode()) {
		// 相手の種類や無敵を切り替える設定メニュー。本編には遷移先が無いので作らない
		states_["TrainingMenu"] = std::make_unique<GameSceneStateTrainingMenu>();
	}
	// トレーニングは何度も入り直すので、開始演出(StageStart)を挟まずすぐ動ける状態から始める
	currentState_ = IsTrainingMode() ? states_["Play"].get() : states_["Start"].get();

	// 入力の受付状態を管理するクラス生成
	inputContext_ = std::make_unique<InputContext>();
	inputContext_->Initialize(&Input::GetInstance());

	// カメラの生成
	std::unique_ptr<GameCamera> camera = std::make_unique<GameCamera>("GameCamera");
	camera->GetTranslate() = {0.096f, 13.4f, -20.0f};
	camera->GetRotate() = {0.5f, -0.005f, 0.0f};
	gameCamera_ = camera.get();
	cameraManager_->AddCamera(std::move(camera));

	// カメラの生成
	std::unique_ptr<ClearCamera> clearCamera = std::make_unique<ClearCamera>("ClearCamera");
	cameraManager_->AddCamera(std::move(clearCamera));

	// 既定のカメラを立てる(無いとアクセス違反になる)
	cameraManager_->SetActiveCamera("GameCamera");

	ParticleManager::GetInstance().CreateParticleGroup("test", "circle.png");
	ParticleManager::GetInstance().CreateParticleGroup("fire", "circle.png");
	ParticleManager::GetInstance().CreateParticleGroup("smoke", "circle.png");
	ParticleManager::GetInstance().CreateParticleGroup("hitSmoke", "hitSmoke.png");
	ParticleManager::GetInstance().CreateParticleGroup("GameCircle", "circle.png");
	ParticleManager::GetInstance().CreateParticleGroup("GameSmoke", "smoke.png");
	// 旧ヒットエフェクト(エディタから見えるように登録だけ残す)
	ParticleManager::GetInstance().CreateParticleGroup("EnemyDamageEffect", "white.png");
	ParticleManager::GetInstance().CreateParticleGroup("PlayerSlashEffect", "circle.png");
	ParticleManager::GetInstance().CreateParticleGroup("EnemyChargeRing", "white.png", PrimitiveType::Ring);
	// 敵の出現演出（収束する黒い粒子）・死亡演出（拡散する黒い粒子）
	ParticleManager::GetInstance().CreateParticleGroup("EnemySpawnParticle", "smoke.png");
	ParticleManager::GetInstance().CreateParticleGroup("EnemyDeathParticle", "smoke.png");
	// 死亡演出でディゾルブの前に立ち上る黒いもや（拡散する粒子よりゆっくり・大きい）
	// 敵とプレイヤーで共有する
	ParticleManager::GetInstance().CreateParticleGroup("DeathSmoke", "smoke.png");
	// ボスのスーパーアーマー中（ノックバック無効）に体から立ち上る紫のオーラ
	ParticleManager::GetInstance().CreateParticleGroup("BossArmorAura", "smoke.png");
	// スーパーアーマー中の被弾で弾かれたことを示す紫の硬い火花
	ParticleManager::GetInstance().CreateParticleGroup("BossArmorHitSpark", "white.png");
	// 強制戦闘エリアの境界を示す格子状の光の壁
	ParticleManager::GetInstance().CreateParticleGroup("BattleAreaWall", "circle.png");

	// 攻撃ヒット時の複合VFX
	if (!ParticleManager::GetInstance().LoadVFX("HitImpact")) {
		// 読めなかった場合はヒット時に何も出なくなる。原因は Debug Log に出る
		assert(false && "Resource/VFX/HitImpact.vfx.json の読み込みに失敗しました");
	}

	// 回避・ダッシュのVFX
	if (!ParticleManager::GetInstance().LoadVFX("DodgeDust")) {
		assert(false && "Resource/VFX/DodgeDust.vfx.json の読み込みに失敗しました");
	}
	if (!ParticleManager::GetInstance().LoadVFX("JustDodgeBurst")) {
		assert(false && "Resource/VFX/JustDodgeBurst.vfx.json の読み込みに失敗しました");
	}

	// スカイボックスを生成
	SkySystem::GetInstance().CreateSkyBox("moonless_golf_4k.dds");

	// ステージの情報を読み込んで生成
	const std::string stagePath = GameSession::GetStagePath();
	// ステージの雰囲気(色調整のパスを先に並べるため、組み立てより先に呼ぶこと)
	const std::string environmentName = SceneLoader::LoadEnvironmentName(stagePath);
	StageDocument::SetEnvironment(environmentName);
	StageEnvironment::Apply(environmentName);

	SceneBuilder::BuildScene(SceneLoader::Load(stagePath));
	// エディタの保存先をいま読んだステージに揃える
	StageDocument::SetPath(stagePath);

	lightManager_->AddLight(std::make_unique<DirectionalLight>("GameDirectionalLight"));

	lockOnSystem_ = std::make_unique<LockOnSystem>();

	// Player が置かれていなければ止める
	player_ = dynamic_cast<Player*>(Object3dManager::GetInstance().FindObject("Player"));
	ASSERT_MSG(player_ != nullptr, ("ステージに Player クラスのオブジェクトがありません。\n  ステージ: " + stagePath + "\n  Hierarchy の「+作成」でクラス Player を置いて保存してください。").c_str());

	player_->SetInput(inputContext_->GetPlayerInput());
	caveDust_ = std::make_unique<CaveDustEmitter>();
	caveDrip_ = std::make_unique<CaveDripEmitter>();
	player_->SetLockOn(lockOnSystem_.get());

	lockOnSystem_->Initialize(inputContext_->GetLockOnInput(), player_);

	// 生成された敵をロックオン対象に設定する
	for (auto* obj : Object3dManager::GetInstance().GetAllObject()) {
		if (auto* enemy = dynamic_cast<Enemy*>(obj)) {
			enemy->SetupLockOn(lockOnSystem_.get());
		}
	}

	gameCamera_->Initialize(player_, lockOnSystem_.get(), inputContext_->GetCameraInput());

	// 攻撃ヒット時の演出をまとめるクラス。カメラとプレイヤーの生成後に接続する
	HitEffectSystem::GetInstance().Initialize(gameCamera_, player_);


	// ボスのHPバー(ポーズの暗幕より先に作ること)
	bossHealthBar_ = std::make_unique<BossHealthBar>();
	bossHealthBar_->Initialize();

	// チュートリアルのスキップ(ポーズの暗幕より先に作ること)
	if (GameSession::IsTutorialStage()) {
		tutorialSkip_ = std::make_unique<TutorialSkipInput>();
		tutorialSkipGauge_ = std::make_unique<TutorialSkipGauge>();
		tutorialSkipGauge_->Initialize();
	}

	// アクションガイド（画面右下の操作案内）。ポーズの暗幕より先に作って、暗幕がこの上に来るようにする
	actionGuideSettings_.RegisterAndLoad();
	actionGuideProvider_ = std::make_unique<PlayerActionAvailability>(*player_, actionGuideCatalog_, actionGuideSettings_);
	actionGuideUI_ = std::make_unique<ActionGuideUI>();
	actionGuideUI_->Initialize();
	ActionGuideSystem::SetCurrent(&actionGuideSystem_);

	mask_ = SpriteManager::GetInstance().CreateSprite(SpriteLayer::UI, "menuMask", "white.png");
	mask_->SetSize({1280.0f, 720.0f});
	mask_->SetColor({0.0f, 0.0f, 0.0f, 0.5f});

	menuUI_ = std::make_unique<MenuUI>();
	menuUI_->Initialize(this);

	// スタイリッシュランクのゲーム中HUD（画面右・中央高さ）
	styleHud_ = std::make_unique<StyleHUD>();
	styleHud_->Initialize();

	// トレーニングの状態表示。ポーズの暗幕より先に作って、暗幕がこの上に来るようにする
	if (IsTrainingMode()) {
		trainingHud_ = std::make_unique<TrainingHUD>();
		trainingHud_->Initialize();

		// 設定メニューは状態表示より後に作る(後から作ったものが手前に出るため)
		trainingMenu_ = std::make_unique<TrainingMenu>();
		trainingMenu_->Initialize();
	}

	// 死亡時の選択肢。ゲーム中のHUDより後に作って、暗幕がHUDの上に来るようにする
	gameOverUI_ = std::make_unique<GameOverUI>();
	gameOverUI_->Initialize();

	// チュートリアルを流すかどうかの判断はここ1か所にまとめる
	const bool tutorialEnabled = GameSession::IsTutorialStage() && GameSettings::GetInstance().IsTutorialEnabled();
	tutorial_ = std::make_unique<TutorialSystem>();
	tutorial_->Initialize(tutorialEnabled);
	// PlayerのチュートリアルサービスをGameSceneのものに接続する
	// (これが無いとPlayer側のGetTutorialService()がnullptrを返しクラッシュする)
	player_->SetTutorialService(tutorial_.get());

	if (IsTrainingMode()) {
		// 相手の生成もリセットの基準位置もここが持つ。プレイヤー生成後に初期化すること
		training_ = std::make_unique<TrainingController>();
		training_->Initialize(player_, lockOnSystem_.get());
	}

	// 最初のステートに入る処理
	// ※必ずプレイヤー生成(BuildScene)後に呼ぶ。StageStartがプレイヤー位置を参照してアップのカメラを作るため
	currentState_->Enter(*this);
}

void GameScene::Finalize() {
	// 洞窟の暗さや空の非表示をタイトルへ持ち越さない
	StageEnvironment::Clear();
	// 振動を次のシーンへ持ち越さない
	GamepadRumble::GetInstance().StopAll();
	// 環境音はループなので、シーンを抜けるときに必ず止める
	SoundManager::GetInstance().StopSE(ambienceVoice_);
	ambienceVoice_ = -1;

	// カメラ・プレイヤーが破棄される前に参照を切る
	HitEffectSystem::GetInstance().Finalize();
	ActionGuideSystem::SetCurrent(nullptr);
	// 出したままの予兆マーカーを次のシーンへ持ち越さない
	AttackTelegraph::GetInstance().Clear();

	states_.clear();
	SpriteManager::GetInstance().DeleteNonPersistentSprite();
	Object3dManager::GetInstance().DeleteAllObject();
	CollisionManager::GetInstance().DeleteAllCollider();
	RendererManager::GetInstance().DeleteAllRenderer();
	CameraManager::GetInstance().DeleteAllCamera();
	LightManager::GetInstance().DeleteAllLight();

	EventManager::GetInstance().Finalize();
}

void GameScene::Update() {
	StageEnvironment::Update(gameCamera_ ? gameCamera_->GetBattleBlend() : 0.0f);
	if (caveDust_ && player_) {
		Vector3 cameraPosition = player_->GetWorldTransform()->GetTranslation();
		if (gameCamera_) {
			const Matrix4x4& cameraWorld = gameCamera_->GetWorldMatrix();
			cameraPosition = {cameraWorld.m[3][0], cameraWorld.m[3][1], cameraWorld.m[3][2]};
		}
		caveDust_->Update(TimeManager::GetVFXDelta(), player_->GetWorldTransform()->GetTranslation(), cameraPosition);
	}
	if (caveDrip_ && player_) {
		caveDrip_->Update(TimeManager::GetVFXDelta(), player_->GetWorldTransform()->GetTranslation());
	}
	// lightManager_->Update();
	// gameUI_->Update();

	// トレーニングの相手の生成・出し直し
	if (training_) {
		const bool inPlay = (currentState_ == states_["Play"].get());
		training_->Update(inPlay);
	}

	// 最寄りの生存敵との距離を渡す(scoreManager->Update() より前に渡すこと)
	if (player_) {
		if (auto* score = player_->GetScoreManager()) {
			const Vector3 playerPos = player_->GetWorldTransform()->GetTranslation();
			float nearest = 1.0e9f;
			for (auto* obj : Object3dManager::GetInstance().GetAllObject()) {
				auto* enemy = dynamic_cast<Enemy*>(obj);
				if (!enemy || !enemy->IsAlive()) continue;
				const Vector3 enemyPos = enemy->GetWorldTransform()->GetTranslation();
				const float dx = enemyPos.x - playerPos.x;
				const float dz = enemyPos.z - playerPos.z;
				const float dist = std::sqrt(dx * dx + dz * dz);
				if (dist < nearest) nearest = dist;
			}
			score->SetNearestEnemyDistance(nearest);
		}
	}

	if (currentState_) {
		currentState_->Update(*this);
	}

	mask_->SetColor({0.0f, 0.0f, 0.0f, maskAlpha_});
	mask_->Update();

	menuUI_->Update();
	gameOverUI_->Update();

	// スタイルランクHUDは戦闘中のみ表示する（死亡演出に入ったら引っ込める）
	if (player_ && styleHud_) {
		auto* score = player_->GetScoreManager();
		if (score && score->IsBattleActive() && !player_->IsDying()) {
			styleHud_->Update(score->GetCurrentRank(), score->GetCurrentScore());
		} else {
			styleHud_->Hide();
		}
	}

	// ボスのHPバー。登場・被弾・撃破の演出は自分で進める。プレイヤーの死亡演出中は引っ込める
	if (bossHealthBar_) {
		bossHealthBar_->Update(player_ && !player_->IsDying());
	}

	// スキップの長押しゲージ
	if (tutorialSkipGauge_ && tutorialSkip_) {
		const bool inPlay = (currentState_ == states_["Play"].get());
		const bool tutorialActive = !tutorial_->IsAllFinished();
		tutorialSkipGauge_->Update(tutorialSkip_->GetProgress(), tutorialSkip_->IsGaugeVisible(), tutorialActive, inPlay, DeltaTime::GetDeltaTime());
	}

	// トレーニングの状態表示。ポーズ・ゲームオーバー・設定メニュー中は邪魔になるので引っ込める
	if (trainingHud_ && training_) {
		if (currentState_ == states_["Play"].get()) {
			trainingHud_->Update(*training_, player_);
		} else {
			trainingHud_->Hide();
		}
	}

	// 設定メニュー(閉じるアニメを進めるため、開いていないフレームでも呼ぶ)
	if (trainingMenu_) {
		trainingMenu_->Update(training_.get());
	}

	inputContext_->Update();

	lockOnSystem_->Update();

	tutorial_->Update();

	Object3dManager::GetInstance().SetDeltaTime(sceneDeltaTime_);

	// 攻撃予兆の寿命を進める(敵の更新より前に呼ぶこと)
	AttackTelegraph::GetInstance().Update(sceneDeltaTime_);
}

void GameScene::LateUpdate() {
	if (!actionGuideUI_ || !actionGuideProvider_ || !player_) return;

	// 調整値はエディタから毎フレーム書き換わりうるので読み直す
	actionGuideSettings_.Apply();

	const ActionGuideContext context = ActionGuideContextBuilder::Build(*player_, inputContext_.get());
	const auto mode = static_cast<ActionGuideMode>(GameSettings::GetInstance().GetActionGuideMode());
	actionGuideSystem_.Update(context, *actionGuideProvider_, actionGuideCatalog_, actionGuideSettings_, mode);

	// ポーズ・ゲームオーバー・設定メニュー中は消す。チュートリアルの部屋ではスキップゲージの上へ逃がす
	const bool inPlay = (currentState_ == states_["Play"].get());
	const float raise = tutorialSkipGauge_ ? actionGuideSettings_.tutorialRoomRaise : 0.0f;
	actionGuideUI_->Update(actionGuideSystem_.GetViewModel(), actionGuideSettings_, inPlay, raise, DeltaTime::GetDeltaTime());
}

void GameScene::Draw() {
	// プレイヤーのスプライト描画
	if (player_) {
		player_->DrawEffect();
	}

	// 敵の軌跡（ボスの噛みつきの風切り・突進の翼の軌跡など）
	for (Object3d* object : Object3dManager::GetInstance().GetAllObject()) {
		if (auto* enemy = dynamic_cast<Enemy*>(object)) {
			enemy->DrawEffect();
		}
	}

	// 敵の攻撃予兆（地面の赤いマーカー）。パーティクルより下に敷く
	AttackTelegraph::GetInstance().Draw();

	// 全パーティクルの描画
	ParticleManager::GetInstance().Draw();
}

#ifdef _DEBUG
void GameScene::DebugUpdate() {
}
#endif // _DEBUG

bool GameScene::IsTrainingMode() const {
	return GameSession::GetMode() == GameMode::Training;
}

void GameScene::ChangeState(const std::string& stateName) {
	currentState_->Exit(*this);
	auto it = states_.find(stateName);
	if (it != states_.end()) {
		currentState_ = it->second.get();
		currentState_->Enter(*this);
	}
}
