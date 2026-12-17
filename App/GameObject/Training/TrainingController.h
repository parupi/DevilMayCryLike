#pragma once
#include <Math/Quaternion.h>
#include <Math/Vector3.h>
#include <cstdint>
#include <string>

class Enemy;
class LockOnSystem;
class Player;

/// <summary>敵にどこまで行動を許すか</summary>
enum class TrainingBehavior {
	Hold, ///< 棒立ち
	MoveOnly, ///< 移動はするが攻撃しない
	Full, ///< 通常どおり

	Count,
};

/// <summary>
/// トレーニングルームの操作をまとめたクラス
/// 敵は削除されるとポインタがダングリングするので名前で持つ
/// </summary>
class TrainingController {
public:
	/// <summary>操作キーの一覧（HUD の案内と実装で同じものを使う）</summary>
	struct KeyHint {
		const char* key;
		const char* action;
	};
	static const KeyHint kKeyHints[];
	static const int32_t kKeyHintCount;

	~TrainingController();

	/// <summary>
	/// いま動いているトレーニングを取得(本編では nullptr)
	/// </summary>
	static TrainingController* GetCurrent() { return current_; }

	/// <summary>プレイヤーの初期位置をここで控えるので、ステージ生成後に呼ぶこと</summary>
	void Initialize(Player* player, LockOnSystem* lockOn);

	/// <summary>
	/// 更新処理
	/// </summary>
	/// <param name="acceptInput">キー操作を受け付けるか</param>
	void Update(bool acceptInput);

	/// <summary>
	/// 設定メニューを開く要求が出ていたら true を返し、要求を下ろす
	/// </summary>
	bool ConsumeMenuRequest();

	/// <summary>設定メニューを開かせる</summary>
	void RequestMenu() { menuRequested_ = true; }

	// 操作

	/// <summary>今の相手を消して、同じ種類を出し直す</summary>
	void RequestRespawn();
	/// <summary>戦う敵を切り替える（EnemyCatalog の並び順のインデックス）</summary>
	void SelectEnemy(int32_t index);
	/// <summary>次の敵へ</summary>
	void SelectNextEnemy();
	/// <summary>プレイヤーを初期位置・全快に戻し、敵も出し直す</summary>
	void ResetAll();

	// 設定

	void SetPlayerInvincible(bool invincible);
	bool IsPlayerInvincible() const { return playerInvincible_; }

	/// <summary>敵を倒せなくする。HP も毎フレーム満タンへ戻すのでゲージは減らない</summary>
	void SetEnemyInvincible(bool invincible);
	bool IsEnemyInvincible() const { return enemyInvincible_; }

	void SetBehavior(TrainingBehavior behavior);
	TrainingBehavior GetBehavior() const { return behavior_; }
	void CycleBehavior();

	/// <summary>倒したあと自動で出し直すか</summary>
	void SetAutoRespawn(bool enable) { autoRespawn_ = enable; }
	bool IsAutoRespawn() const { return autoRespawn_; }

	void SetHudVisible(bool visible) { hudVisible_ = visible; }
	bool IsHudVisible() const { return hudVisible_; }

	// 参照

	/// <summary>今の相手。出し直しの合間や撃破直後は nullptr になる</summary>
	Enemy* GetEnemy() const;
	int32_t GetEnemyIndex() const { return enemyIndex_; }
	/// <summary>今選んでいる敵の表示名（EnemyCatalog のもの）</summary>
	const std::string& GetEnemyDisplayName() const;

	static const char* BehaviorLabel(TrainingBehavior behavior);
	const char* GetBehaviorLabel() const { return BehaviorLabel(behavior_); }

private:
	// 相手を1体作って出現させる
	void SpawnEnemy();
	// 今いる相手を死亡演出に乗せて片付ける（武器・判定の後始末は各クラスが持っている）
	void RemoveCurrentEnemy();
	// スイッチの内容を相手へ反映する。出し直すたびに新しい個体になるので毎フレーム掛ける
	void ApplySettings(Enemy* enemy);
	void HandleInput();

	Player* player_ = nullptr;
	LockOnSystem* lockOn_ = nullptr;

	// リセットで戻す位置。ステージデータに書かれた Player の初期値
	Vector3 playerStartPos_{};
	Quaternion playerStartRot_{};

	int32_t enemyIndex_ = 0;
	std::string enemyName_; ///< 生成した相手の名前（空なら未生成）
	int32_t spawnSerial_ = 0; ///< 名前を一意にするための連番

	/// <summary>
	/// 最初の生成を遅らせるフレーム数(コライダーが更新される前に接地処理をしないように)
	/// </summary>
	int32_t spawnDelayFrames_ = 0;
	float autoRespawnTimer_ = 0.0f;

	/// <summary>設定メニューを開く要求。ConsumeMenuRequest() で下ろす</summary>
	bool menuRequested_ = false;

	bool playerInvincible_ = false;
	bool enemyInvincible_ = false;
	bool autoRespawn_ = true;
	bool hudVisible_ = true;
	TrainingBehavior behavior_ = TrainingBehavior::Full;

	static TrainingController* current_;

	/// <summary>倒れてから次の相手が出るまでの間（秒）</summary>
	static constexpr float kAutoRespawnDelay = 0.8f;
	/// <summary>相手の名前の接頭辞</summary>
	static constexpr const char* kEnemyNamePrefix = "TrainingEnemy";
};
