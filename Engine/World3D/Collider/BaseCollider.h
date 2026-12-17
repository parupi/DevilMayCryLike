#pragma once
#include <string>
#include <memory>
#include <World3D/WorldTransform.h>
#include <GameData/CollisionCategory.h>
enum class CollisionShapeType {
	AABB,
	Sphere,
	OBB,
};

class Object3d;

class BaseCollider {
public:
	virtual void Initialize() = 0;
	virtual void Update() = 0;
	virtual void DrawDebug() = 0;
	virtual CollisionShapeType GetShapeType() const = 0;
	virtual void SetOwner(Object3d* owner) { owner_ = owner; }

	// 判定の有効・無効
	virtual void SetColliderActive(bool active) = 0;
	virtual bool IsColliderActive() const = 0;

	// 既定は None
	CollisionCategory category_ = CollisionCategory::None;
	std::string name_;
	Object3d* owner_ = nullptr;
	std::unique_ptr<WorldTransform> transform_;
	bool isAlive = true;
};

