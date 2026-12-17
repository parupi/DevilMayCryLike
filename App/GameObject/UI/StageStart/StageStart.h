#pragma once
#include <Math/Vector3.h>

class StageStart {
public:
	StageStart() = default;
	~StageStart() = default;
	// 初期化処理
	void Initialize();
	// 更新処理
	void Update();

	bool IsComplete() const { return isComplete_; }

private:
	void Complete();
	// GameCameraを引きの到達点（プレイヤーの背後）へ先に置く
	void PrepareGameCamera();

	bool isComplete_ = false;

	// プレイヤーの向き
	Vector3 playerForward_{0.0f, 0.0f, 1.0f};
};

