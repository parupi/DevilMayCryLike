#pragma once
#include "GameObject/UI/Common/ConfirmDialog.h"
#include "GameObject/UI/Common/ControlsPanel.h"
#include "GameObject/UI/Common/MenuItemList.h"
#include "GameObject/UI/Common/MenuNavigator.h"
#include "GameObject/UI/Common/OptionPanel.h"

#include <Graphics/Text/TextLabel.h>
#include <memory>

/// <summary>
/// タイトルの選択メニュー
/// </summary>
class TitleMenu {
public:
	/// <summary>選ばれた結果。TitleScene が毎フレーム見る</summary>
	enum class Result {
		None,
		StartGame,
		/// <summary>
		/// トレーニングルームへ入る
		/// </summary>
		StartTraining,
		Quit,
	};

	/// <summary>下敷きに使うテクスチャ。TitleScene の Initialize で読み込んでおくこと</summary>
	static void LoadTextures();

	void Initialize();

	/// <summary>メニューを開く</summary>
	void Open();
	/// <summary>メニューを閉じる</summary>
	void Close();

	void Update();

	Result GetResult() const { return result_; }
	/// <summary>開いている（フェード中を含む）か</summary>
	bool IsOpen() const { return phase_ != Phase::Hidden; }

private:
	/// <summary>項目</summary>
	enum class Item {
		GameStart,
		Training,
		Controls,
		Option,
		Quit,
	};

	enum class Phase {
		Hidden,
		Root, // 一覧を操作している
		Controls, // 操作説明を開いている
		Option, // 設定を開いている
		Confirm, // 終了するか確認している
		Closing, // 閉じきるのを待っている
	} phase_ = Phase::Hidden;

	// 一覧の操作
	void UpdateRoot();
	// 選ばれた項目を実行する
	void Decide();
	// 一覧の見た目を今の状態に合わせる
	void RefreshRoot();

	MenuNavigator navigator_{};
	MenuItemList itemList_{};
	ConfirmDialog confirmDialog_{};

	std::unique_ptr<ControlsPanel> controlsPanel_ = nullptr;
	std::unique_ptr<OptionPanel> optionPanel_ = nullptr;

	TextLabel* hint_ = nullptr; ///< 決定・戻るの操作案内

	Result result_ = Result::None;

	/// <summary>一覧の表示量</summary>
	float rootAlpha_ = 0.0f;

	// レイアウト・演出パラメータ
	static constexpr float kItemStartY = 386.0f;
	static constexpr float kItemSpacing = 58.0f;
	static constexpr float kItemFontSize = 44.0f;
	static constexpr float kFadeTime = 0.22f;
};
