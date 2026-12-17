#pragma once
#include "World3D/Object/Object3d.h"
#include "World3D/Object/Model/Animation/BoneAttachment.h"
#include <GameData/Score/StylishScoreManager.h>
#include <string>
#include <unordered_set>

class Player;
class Enemy;
class BaseRenderer;
class PlayerWeapon : public Object3d {
public:
	/// <summary>剣を今どこが動かしているか</summary>
	enum class HoldMode {
		Swing, ///< 攻撃の制御点が動かす
		Hand, ///< 手のボーンに持たせる（コンボの合間）
		Back, ///< 背中に背負う
	};

	PlayerWeapon(std::string objectName);
	~PlayerWeapon() override = default;
	// 初期
	void Initialize() override;
	// 更新
	void Update(float deltaTime) override;
	// 描画
	void Draw() override;

#ifdef _DEBUG
	void DebugGui() override;
#endif // _DEBUG
	// 衝突した
	void OnCollisionEnter([[maybe_unused]] BaseCollider* other) override;
	// 衝突中
	void OnCollisionStay([[maybe_unused]] BaseCollider* other) override;
	// 離れた
	void OnCollisionExit([[maybe_unused]] BaseCollider* other) override;

	// アクセッサ
	void SetIsAttack(bool flag) { isAttack_ = flag; }
	void SetPlayer(Player* player) { player_ = player; }
	void SetScoreManager(StylishScoreManager* scoreManager) { scoreManager_ = scoreManager; }
	/// <summary>
	/// この攻撃で当てた敵の記録を空にする(攻撃の出始めと多段ヒットの段の区切りで呼ぶ)
	/// </summary>
	void ResetHitTargets() { hitTargets_.clear(); }

	/// <summary>刃先のワールド座標（今のワールド行列から計算する）</summary>
	Vector3 GetBladeTipWorld();
	/// <summary>刃の根本（鍔のすぐ上）のワールド座標</summary>
	Vector3 GetBladeBaseWorld();

	// 手のボーンへ持たせる
	// <summary>
	// 剣を手のボーンへ持たせる準備
	// </summary>
	void InitializeGrip(BaseRenderer* modelRenderer);

	/// <summary>
	/// 手または背中の姿勢へ寄せる(スキンのポーズ更新より後に呼ぶこと)
	/// </summary>
	void UpdateGrip(float deltaTime);

	/// <summary>
	/// 持ち方を切り替える
	/// </summary>
	void SetHoldMode(HoldMode mode);
	HoldMode GetHoldMode() const { return holdMode_; }
	/// <summary>
	/// 背負ったときの姿勢
	/// </summary>
	void SetBackPose(const Vector3& position, const Vector3& rotationDegree) {
		backPosition_ = position;
		backRotation_ = rotationDegree;
	}
	/// <summary>今の持ち方の姿勢へ寄っている割合（0=寄せ始め / 1=寄せ終わり）</summary>
	float GetGripWeight() const { return gripWeight_; }
	/// <summary>手のボーンに握りのオフセットを載せた姿勢</summary>
	bool GetGripPose(Vector3& outPosition, Quaternion& outRotation) const;

	/// <summary>
	/// 今の剣を握るときの手の姿勢(matWorld は1フレーム古いので今フレームの値から組むこと)
	/// </summary>
	void GetHoldPoseLocal(Vector3& outPosition, Quaternion& outRotation) const;

#ifdef _DEBUG
	/// <summary>握りの調整UI（Player ウィンドウから呼ばれる）</summary>
	void DrawGripEditor();
#endif // _DEBUG

private:
	// GlobalVariables から握りの調整値を読む（エディタで動かしながら合わせられるよう毎フレーム）
	void LoadGripParams();
	// 敵に触れていたら当てる（まだ当てていなければ）。OnCollisionEnter / Stay の両方から呼ぶ
	void TryHitEnemy(BaseCollider* other);

	bool isAttack_ = false;
	// 今の攻撃で当てた敵(比べるだけで中身は触らない)
	std::unordered_set<const Enemy*> hitTargets_;
	// 当たり判定（OBB）の基準の大きさ。攻撃ごとの倍率（Hitbox Scale）はこれに掛ける
	Vector3 baseHalfExtents_ = {0.5f, 1.0f, 0.5f};

	StylishScoreManager* scoreManager_;
	// プレイヤーの生ポインタ（武器からプレイヤーの状態を参照するために必要）
	Player* player_ = nullptr;
	// 移動と回転の初期位置
	Vector3 defaultPosition_ = {0.0f, 0.6f, -0.5f};
	Vector3 defaultRotation_ = {0.0f, 90.0f, 150.0f};

	// 刃先と刃の根本のローカル位置
	Vector3 bladeTipOffset_ = {0.0f, 1.35f, 0.0f};
	Vector3 bladeBaseOffset_ = {0.0f, -0.65f, 0.0f};

	// 手のボーンへの追従
	BoneAttachment grip_;
	BaseRenderer* gripRenderer_ = nullptr;
	// レンダラーが先にできていないことがあるので、スキンインスタンスが取れるまで初期化を待つ
	bool gripReady_ = false;
	// 最初は背負った状態（Initialize で置く既定の姿勢が納刀モーションの最後と同じ）
	HoldMode holdMode_ = HoldMode::Back;
	// 今の持ち方の姿勢へ寄せる割合。持ち方を変えたら 0 から上げ直して、剣が飛ばないようにする
	float gripWeight_ = 0.0f;

	// 背負ったときの姿勢
	Vector3 backPosition_{};
	Vector3 backRotation_{};

	// GlobalVariables "PlayerWeapon" の調整値
	std::string gripBoneName_ = "Palm.R";
	Vector3 gripOffsetPosition_ = {0.0f, -1.1f, 0.0f};
	Vector3 gripOffsetRotation_ = {180.0f, 0.0f, 0.0f};
	float gripBlendSpeed_ = 14.0f;
	bool gripEnabled_ = true;

	static constexpr const char* kGripGroupName = "PlayerWeapon";
	static constexpr const char* kGripDirectoryName = "Player";
};

