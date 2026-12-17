#pragma once
#include <string>

/// <summary>
/// 今回のプレイをどう始めるか
/// </summary>
enum class GameMode {
	Story, ///< 本編
	Training, ///< トレーニングルーム
};

namespace GameSession {

	/// <summary>トレーニングルームのステージ</summary>
	constexpr const char* kTrainingStagePath = "Resource/Stage/Training.json";

	/// <summary>本編の前半</summary>
	constexpr const char* kTutorialStagePath = "Resource/Stage/Tutorial.json";

	/// <summary>本編の後半</summary>
	constexpr const char* kBossStagePath = "Resource/Stage/Boss.json";

	GameMode GetMode();

	/// <summary>
	/// 本編として始める
	/// </summary>
	void BeginStory();

	/// <summary>
	/// ボス戦の部屋へ進む(GameScene が読み直す前に呼ぶ)
	/// </summary>
	void AdvanceToBossBattle();

	/// <summary>
	/// 本編で読むステージを直接指定する
	/// </summary>
	void BeginStoryAt(const std::string& stagePath);

	/// <summary>本編のチュートリアルの部屋にいるか</summary>
	bool IsTutorialStage();

	/// <summary>
	/// トレーニングとして始める
	/// </summary>
	void BeginTraining(const std::string& enemyClassName = std::string());

	/// <summary>トレーニングで戦う敵のクラス名</summary>
	const std::string& GetTrainingEnemyClass();

	/// <summary>今のモードで読むべきステージのパス</summary>
	std::string GetStagePath();

	// 起動時の行き先（Debug 限定）

	/// <summary>
	/// 起動時に最初に入るシーン名を決める
	/// </summary>
	std::string ResolveBootScene();

#ifdef _DEBUG

	/// <summary>Debug 限定の起動設定</summary>
	struct BootSettings {
		bool bootToTraining = false;
		/// <summary>直行するときに出す敵</summary>
		std::string enemyClassName;
	};

	const BootSettings& GetBootSettings();

	/// <summary>設定を書き換えてファイルへ保存する</summary>
	void SetBootSettings(const BootSettings& settings);

#endif // _DEBUG

}
