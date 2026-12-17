#pragma once
#include <cstdint>

class Sprite;

/// <summary>
/// チュートリアルの説明文を載せる装飾パネル
/// </summary>
class TutorialDecoration {
public:
	TutorialDecoration() = default;
	~TutorialDecoration() = default;
	// 初期化
	void Initialize();
	// 更新処理
	void Update();
	// 表示開始
	void Start();
	// 表示終了
	void End();
	// 非アクティブな状態かどうか（表示中に再度Startさせないための判定に使う）
	bool IsInactive() const { return state_ == State::Inactive; }
private:
	// 今の出具合（progress_）を各スプライトへ反映する
	void Apply();

	// チュートリアルの状態
	enum class State {
		Inactive, // 非アクティブな状態
		Start, // 開始中
		Active, // アクティブな状態
		End, // 終了中
	}state_ = State::Inactive;

	// 出具合(0で消えていて、1で出きっている)
	float progress_ = 0.0f;

	Sprite* panel_ = nullptr;
	Sprite* upDivider_ = nullptr;
	Sprite* underDivider_ = nullptr;
	// 四隅の飾り。左上・右上・左下・右下の順
	static constexpr int32_t kCornerCount = 4;
	Sprite* corners_[kCornerCount] = {};
};
