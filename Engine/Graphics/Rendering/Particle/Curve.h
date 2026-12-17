#pragma once
#include <vector>

/// <summary>カーブ上の1点。time は 0〜1 に正規化した寿命進行度</summary>
struct CurveKey {
	float time;
	float value;
};

/// <summary>
/// 時間によるスカラー値の変化を表すカーブ(キーが無ければ 1.0f を返す)
/// </summary>
class Curve {
public:
	Curve() = default;

	/// <summary>t(0〜1)における値を取得する</summary>
	float Evaluate(float t) const;

	/// <summary>キーが1つも無い（＝カーブ未設定）か</summary>
	bool IsEmpty() const { return keys_.empty(); }

	/// <summary>キーを差し替える（時刻順に整列される）</summary>
	void SetKeys(std::vector<CurveKey> keys);
	void Clear() { keys_.clear(); }

	const std::vector<CurveKey>& GetKeys() const { return keys_; }
	/// <summary>エディタからの直接編集用。編集後は SortKeys() を呼ぶこと</summary>
	std::vector<CurveKey>& GetKeysForEdit() { return keys_; }
	/// <summary>キーを時刻順に並べ直す</summary>
	void SortKeys();

	/// <summary>from → to へ一直線に変化するカーブを作る</summary>
	static Curve Linear(float from, float to);
	/// <summary>常に一定値を返すカーブを作る</summary>
	static Curve Constant(float value);

private:
	// time の昇順で保持する
	std::vector<CurveKey> keys_;
};
