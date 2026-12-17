#pragma once
#ifdef _DEBUG

/// <summary>
/// デバッグ描画の表示トグル
/// </summary>
namespace EditorDebugDraw {

	enum class Flag {
		Collider, // コライダーのワイヤー表示
		LightGizmo, // ライト位置・範囲のギズモ
		AttackTrail, // 攻撃の制御点とカーブ
		Grid, // ワールドのグリッド
		Count,
	};

	/// <summary>そのデバッグ描画が有効か</summary>
	bool IsEnabled(Flag flag);
	/// <summary>有効／無効を設定する</summary>
	void SetEnabled(Flag flag, bool enabled);

	/// <summary>"Debug Draw" メニューの中身を描く</summary>
	void DrawMenu();

	/// <summary>
	/// グリッドを描く
	/// </summary>
	void DrawGrid();

	/// <summary>保存された状態を読み込む。起動時に一度だけ呼ぶ</summary>
	void LoadSettings();
	/// <summary>現在の状態を保存する</summary>
	void SaveSettings();

}

#endif // _DEBUG
