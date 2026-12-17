#pragma once
#include "World3D/Camera/BaseCamera.h"
#include <Scene/BaseScene.h>
#include "Scene/SceneManager.h"
#include <memory>
#include <World3D/Camera/CameraManager.h>
#include <World3D/Light/LightManager.h>
#include <Scene/Transition/SceneTransitionController.h>
#include <GameObject/Camera/TitleCamera.h>
#include <GameObject/UI/TitleUI/TitleUI.h>
#include <GameObject/UI/TitleUI/TitleMenu.h>
#include <Graphics/Rendering/Particle/ParticleManager.h>
#include <GameObject/Effect/CaveDustEmitter.h>

/// <summary>
/// タイトルシーンを管理するクラス
/// </summary>
class TitleScene : public BaseScene {
public:
	TitleScene() = default;
	~TitleScene() = default;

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

#ifdef _DEBUG
	/// <summary>
	/// デバッグ用更新処理
	/// </summary>
	void DebugUpdate() override;
#endif // _DEBUG

private:
	/// <summary>
	/// シーンの状態を変更する
	/// </summary>
	void ChangePhase();

	/// <summary>
	/// メニューで選ばれた結果を実行する
	/// </summary>
	void ApplyMenuResult();

	/// <summary>
	/// プレイヤーを照らすポイントライトを明滅させる
	/// </summary>
	void UpdateLightPulse();

private:
	TitleCamera* camera_ = nullptr; ///< タイトルシーン専用カメラ
	CameraManager* cameraManager_ = &CameraManager::GetInstance(); ///< カメラ管理クラス

	// ライト・遷移・UI
	LightManager* lightManager_ = &LightManager::GetInstance(); ///< ライト管理クラス
	std::unique_ptr<TitleUI> titleUI_ = nullptr; ///< タイトル画面のUI要素管理
	std::unique_ptr<TitleMenu> titleMenu_ = nullptr; ///< 操作案内のあとに出る選択メニュー
	/// 洞窟の埃（プレイヤーのまわりと、プレイヤーの真上から差す天井の光の中）
	std::unique_ptr<CaveDustEmitter> caveDust_;

	/// <summary>アプリの終了処理に入ったか</summary>
	bool isQuitting_ = false;

	/// <summary>明滅させるポイントライトの名前</summary>
	static constexpr const char* kPointLightName = "TitlePoint";
	/// <summary>明滅の中心になる明るさ</summary>
	float basePointLightIntensity_ = 0.0f;
	/// <summary>明滅の位相に使う経過時間</summary>
	float lightPulseTimer_ = 0.0f;
};
