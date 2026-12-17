#pragma once
#include "World3D/Object/Object3d.h"
#include "World3D/Object/Model/Animation/BoneAttachment.h"
#include "GameObject/Character/CharacterStructs.h"

/// <summary>
/// 見た目を持たない攻撃判定(スキンモデルのジョイントに追従する)
/// </summary>
class EnemyHitbox : public Object3d {
public:
	EnemyHitbox(std::string objectName) : Object3d(objectName) {}
	~EnemyHitbox() override = default;

	void Initialize() override;

	/// <summary>追従先のスキンモデルを描いているレンダラーを渡す</summary>
	void SetupAttachment(BaseRenderer* skinnedRenderer);

	/// <summary>
	/// 判定を有効にする(halfExtents と offset はワールド単位で渡すこと)
	/// </summary>
	void Activate(const std::string& jointName, const Vector3& halfExtents, const Vector3& offset, const DamageInfo& damage);

	/// <summary>
	/// 体の正面基準で判定を出す
	/// </summary>
	void ActivateOriented(const Vector3& halfExtents, const Vector3& offset, const DamageInfo& damage);

	/// <summary>判定を無効にする</summary>
	void Deactivate();

	bool IsActive() const { return active_; }

	/// <summary>
	/// ジョイントの現在行列を取り込む(敵のポーズ更新より後に呼ぶこと)
	/// </summary>
	void Apply();

	/// <summary>この判定で与えるダメージ</summary>
	const DamageInfo& GetDamageInfo() const { return damage_; }

	void OnCollisionEnter([[maybe_unused]] BaseCollider* other) override {}
	void OnCollisionStay([[maybe_unused]] BaseCollider* other) override {}
	void OnCollisionExit([[maybe_unused]] BaseCollider* other) override {}

private:
	// コライダーの isActive を切り替える（見つからなければ何もしない）
	void SetColliderActive(bool active);

	// 親（レンダラー）の縮小を打ち消して、引数をワールド単位として扱えるようにする
	Vector3 UndoParentScale(const Vector3& value) const;

	BoneAttachment attachment_;
	BaseRenderer* skinnedRenderer_ = nullptr;
	DamageInfo damage_{};
	bool active_ = false;
	// ジョイント追従か（false なら ActivateOriented による体の正面基準）
	bool useBone_ = true;
};
