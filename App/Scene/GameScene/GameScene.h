#pragma once
#include "Scene/BaseScene.h"

#include "GameObject/Camera/GameCamera.h"
#include "World3D/Light/LightManager.h"
#include "GameObject/UI/StageStart/StageStart.h"
#include "GameObject/Character/Player/Player.h"
#include "GameObject/Camera/ClearCamera.h"
#include "GameObject/UI/GameUI/GameUI.h"
#include "Scene/GameScene/State/GameSceneStateBase.h"
#include "GameObject/UI/Menu/MenuUI.h"
#include "GameObject/UI/Menu/GameOverUI.h"
#include "GameObject/UI/StyleHUD/StyleHUD.h"
#include "GameObject/UI/BossHealthBar/BossHealthBar.h"
#include "GameObject/Training/TrainingController.h"
#include "GameObject/UI/Training/TrainingHUD.h"
#include "GameObject/UI/Training/TrainingMenu.h"
#include <memory>
#include "GameObject/Effect/CaveDustEmitter.h"
#include "GameObject/Effect/CaveDripEmitter.h"
#include "Input/InputContext.h"
#include "Tutorial/System/TutorialSystem.h"
#include "Tutorial/Skip/TutorialSkipInput.h"
#include "Tutorial/Skip/TutorialSkipGauge.h"
#include "ActionGuide/ActionGuideSettings.h"
#include "ActionGuide/ActionGuideCatalog.h"
#include "ActionGuide/ActionAvailabilityProvider.h"
#include "ActionGuide/ActionGuideSystem.h"
#include "ActionGuide/ActionGuideUI.h"
#include "Graphics/Rendering/Sprite/AnimatedSprite.h"

/// <summary>
/// ゲーム本編のシーンを管理するクラス
/// </summary>
class GameScene : public BaseScene {
public:
	GameScene() = default;
	~GameScene() = default;

	/// <summary>
	/// 初期化処理
	/// </summary>
	void Initialize() override;

	/// <summary>
	/// 終了処理
	/// </summary>
	void Finalize() override;

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update() override;

	/// <summary>
	/// 描画処理
	/// </summary>
	void Draw() override;

	/// <summary>
	/// オブジェクトの更新の後に呼ばれる
	/// </summary>
	void LateUpdate() override;

#ifdef _DEBUG
	/// <summary>
	/// デバッグ用更新処理
	/// </summary>
	void DebugUpdate() override;
#endif // _DEBUG

	/// <summary>トレーニングルームとして動いているか（本編ならfalse）</summary>
	bool IsTrainingMode() const;

	/// <summary>
	/// トレーニングの操作(本編では nullptr)
	/// </summary>
	TrainingController* GetTrainingController() { return training_.get(); }

	/// <summary>トレーニングの設定メニュー。本編では nullptr</summary>
	TrainingMenu* GetTrainingMenu() { return trainingMenu_.get(); }

	// ステートを切り替える
	void ChangeState(const std::string& stateName);

	void SetSceneTime(float time) { sceneDeltaTime_ = time; }

	float GetMaskAlpha() const { return maskAlpha_; }
	void SetMaskAlpha(float alpha) { maskAlpha_ = alpha; }

	// メニューのUIをまとめたクラスを取得
	MenuUI* GetMenuUI() { return menuUI_.get(); }
	GameOverUI* GetGameOverUI() { return gameOverUI_.get(); }
	// 入力の受付状態を管理するクラスを取得
	InputContext* GetInputContext() { return inputContext_.get(); }

	TutorialService* GetTutorialService() { return tutorial_.get(); }
	/// <summary>チュートリアルのスキップ(チュートリアルの部屋以外では nullptr)</summary>
	TutorialSkipInput* GetTutorialSkip() { return tutorialSkip_.get(); }
	TutorialSkipGauge* GetTutorialSkipGauge() { return tutorialSkipGauge_.get(); }
	// プレイヤーを取得（ステート側からスコア・戦闘状態を引くのに使う）
	Player* GetPlayer() { return player_; }
private:
	std::unordered_map<std::string, std::unique_ptr<GameSceneStateBase>> states_;
	GameSceneStateBase* currentState_ = nullptr;
	// ダンジョンの空気（ループ）の再生番号。Finalize で必ず止める
	int ambienceVoice_ = -1;
	// 入力をまとめたクラス
	std::unique_ptr<InputContext> inputContext_ = nullptr;
	// ロックオンの処理を行うクラス
	std::unique_ptr<LockOnSystem> lockOnSystem_ = nullptr;

	CameraManager* cameraManager_ = &CameraManager::GetInstance(); ///< カメラ管理クラス
	GameCamera* gameCamera_ = nullptr; ///< ゲームシーン専用カメラ

	LightManager* lightManager_ = &LightManager::GetInstance(); ///< ライト管理クラス

	Player* player_ = nullptr; ///< プレイヤーオブジェクトへのポインタ
	/// 洞窟の空気中を漂う埃。雰囲気（StageEnvironment）が無いステージでは何もしない
	std::unique_ptr<CaveDustEmitter> caveDust_;
	/// 洞窟の天井から落ちる水滴と波紋。ステージの岩の位置から落とすので、ステージを組み立てた後に作る
	std::unique_ptr<CaveDripEmitter> caveDrip_;

	std::unique_ptr<GameUI> gameUI_;

	// マスクを掛けるためのスプライト
	Sprite* mask_ = nullptr;
	float maskAlpha_ = 0.0f;

	// メニューのスプライト
	std::unique_ptr<MenuUI> menuUI_ = nullptr;
	std::unique_ptr<GameOverUI> gameOverUI_ = nullptr;
	// スタイリッシュランクのゲーム中HUD
	std::unique_ptr<StyleHUD> styleHud_ = nullptr;
	// ボスのHPバー（画面上部中央）
	std::unique_ptr<BossHealthBar> bossHealthBar_ = nullptr;

	// トレーニングルーム。本編では作らない
	std::unique_ptr<TrainingController> training_ = nullptr;
	std::unique_ptr<TrainingHUD> trainingHud_ = nullptr;
	std::unique_ptr<TrainingMenu> trainingMenu_ = nullptr;
	// シーン全体のデルタタイム
	float sceneDeltaTime_ = 0.0f;

	std::unique_ptr<TutorialSystem> tutorial_ = nullptr;
	// チュートリアルのスキップ。チュートリアルの部屋でだけ作る
	std::unique_ptr<TutorialSkipInput> tutorialSkip_ = nullptr;
	std::unique_ptr<TutorialSkipGauge> tutorialSkipGauge_ = nullptr;

	// アクションガイド（画面右下の操作案内）。戦闘ロジックは読むだけで、ここから何も変えない
	ActionGuideSettings actionGuideSettings_;
	ActionGuideCatalog actionGuideCatalog_;
	std::unique_ptr<PlayerActionAvailability> actionGuideProvider_ = nullptr;
	ActionGuideSystem actionGuideSystem_;
	std::unique_ptr<ActionGuideUI> actionGuideUI_ = nullptr;
};
