#pragma once
#include <map>
#include <string>
#include <vector>
#include <Math/Vector3.h>
#include <Math/Quaternion.h>
#include "World3D/Object/Model/ModelStructs.h"

struct aiScene;

// 任意の時刻のキーフレーム値を取り出す
Vector3 SampleCurve(const std::vector<KeyframeVector3>& keyframes, float time);
Quaternion SampleCurve(const std::vector<KeyframeQuaternion>& keyframes, float time);

/// <summary>
/// モデル1つぶんのアニメーションクリップ集合(再生状態は持たない)
/// </summary>
class AnimationClipSet {
public:
	/// <summary>
	/// 読み込み済みの aiScene からクリップを取り出す
	/// </summary>
	void LoadFromScene(const aiScene* scene);

	/// <summary>
	/// .anim.json があればイベントを読む(クリップを読み終えた後に呼ぶこと)
	/// </summary>
	void LoadEvents(const std::string& filename);

	/// <summary>
	/// クリップにイベントを1つ足す
	/// </summary>
	void AddEvent(const std::string& clipName, float time, const std::string& tag);

	// index 番目のイベントを消す。範囲外は無視
	void RemoveEvent(const std::string& clipName, size_t index);
	// 時刻を編集した後に呼ぶ。time 昇順に並べ直す
	void SortEvents(const std::string& clipName);
	// 編集用。エディタ以外からは触らないこと
	std::vector<AnimationEvent>* GetEventsMutable(const std::string& clipName);

	/// <summary>
	/// イベント定義を .anim.json へ書き出す
	/// </summary>
	bool SaveEvents(const std::string& filename) const;

	// 見つからなければ nullptr
	const AnimationData* Find(const std::string& name) const;

	// 最初のクリップ（名前順）。1つも無ければ nullptr
	const AnimationData* GetDefaultClip() const;
	const std::string& GetDefaultClipName() const { return defaultClipName_; }

	bool Empty() const { return clips_.empty(); }
	size_t Size() const { return clips_.size(); }
	// エディタ・デバッグ用の一覧
	std::vector<std::string> GetClipNames() const;

private:
	std::map<std::string, AnimationData> clips_;
	std::string defaultClipName_;
};
