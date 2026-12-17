#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include "Curve.h"
#include "Gradient.h"

/// <summary>
/// パーティクルグループ1つぶんの時間変化カーブ
/// </summary>
struct ParticleCurves {
	/// <summary>スケール倍率</summary>
	Curve sizeCurve;
	/// <summary>アルファ倍率</summary>
	Curve alphaCurve;
	/// <summary>色</summary>
	Gradient colorGradient;

	/// <summary>カーブが1つも設定されていないか（＝従来挙動で動かす）</summary>
	bool IsEmpty() const {
		return sizeCurve.IsEmpty() && alphaCurve.IsEmpty() && colorGradient.IsEmpty();
	}

	/// <summary>.curve.json へ保存する</summary>
	void Save(const std::string& groupName) const;
	/// <summary>
	/// .curve.json から読み込む
	/// </summary>
	/// <returns>読み込めたら true</returns>
	bool Load(const std::string& groupName);

	/// <summary>保存先のファイルパスを組み立てる</summary>
	static std::string MakeFilePath(const std::string& groupName);

	/// <summary>
	/// JSON にする
	/// </summary>
	nlohmann::json ToJson() const;
	/// <summary>ToJson() の形から読む</summary>
	void FromJson(const nlohmann::json& object);
};
