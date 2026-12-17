#pragma once
#ifdef _DEBUG

#include <imgui/imgui.h>

/// <summary>
/// ゲームビューの上に重ねる、選択オブジェクト操作用のギズモ
/// </summary>
namespace EditorGizmo {

	/// <summary>ギズモの操作モード</summary>
	enum class Operation {
		Translate, // 移動
		Rotate, // 回転
		Scale, // 拡縮（常にローカル軸）
	};

	/// <summary>移動・回転の基準にする座標系</summary>
	enum class Space {
		World, // ワールド軸
		Local, // オブジェクトの姿勢に沿った軸
	};

	// 状態

	/// <summary>ギズモを表示・操作できるか</summary>
	bool IsEnabled();
	void SetEnabled(bool enabled);

	Operation GetOperation();
	void SetOperation(Operation operation);

	Space GetSpace();
	void SetSpace(Space space);

	/// <summary>今ドラッグ中か（ゲーム側の入力を止めたいときに使う）</summary>
	bool IsUsing();

	/// <summary>ハンドルにカーソルが乗っているか</summary>
	bool IsOver();

	// 駆動

	/// <summary>
	/// ギズモを描いて操作させる(ImGui::Image の直後に呼ぶこと)
	/// </summary>
	/// <param name="imagePos">画像の左上のスクリーン座標</param>
	/// <param name="imageSize">画像の表示サイズ</param>
	void DrawOverlay(const ImVec2& imagePos, const ImVec2& imageSize);

	/// <summary>"Gizmo" メニューの中身を描く</summary>
	void DrawMenu();

	/// <summary>ショートカットを処理する。毎フレーム1回だけ呼ぶ</summary>
	void HandleShortcuts();

	/// <summary>保存された設定を読み込む。起動時に一度だけ</summary>
	void LoadSettings();
	/// <summary>現在の設定を保存する</summary>
	void SaveSettings();

}

#endif // _DEBUG
