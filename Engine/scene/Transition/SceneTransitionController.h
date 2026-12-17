#pragma once
#include <string>
#include <mutex>
#include <memory>
class SceneTransitionController {
private:
	SceneTransitionController() = default;
	SceneTransitionController(const SceneTransitionController&) = delete;
	SceneTransitionController& operator=(const SceneTransitionController&) = delete;
public:
	// インスタンスの取得
	static SceneTransitionController& GetInstance();
	// シーンの切り替えをリクエスト
	void RequestSceneChange(const std::string& nextScene, bool useTransition = true);
	/// <summary>
	/// フェードインだけを始める
	/// </summary>
	void BeginFadeIn();
	/// <summary>
	/// アプリの終了を要求する
	/// </summary>
	void RequestApplicationQuit();
	// 更新処理
	void Update();
	// 終了処理
	void Finalize();

private:
	enum class State {
		Idle,
		FadeOut, // フェードアウト中
		ChangingScene, // シーンの切り替え
		FadeIn, // フェードイン中
		Quitting, // 暗転しきったらアプリを終了する
	}state_ = State::Idle;

	std::string nextScene_;
	bool useTransition_ = false;
};

