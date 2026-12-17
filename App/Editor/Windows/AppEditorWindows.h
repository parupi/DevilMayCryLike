#pragma once
#ifdef _DEBUG

/// <summary>
/// ゲーム固有のエディタウィンドウ
/// </summary>
namespace AppEditor {

	void DrawPlayerWindow(); // プレイヤーの状態 + 攻撃プレビュー
	void DrawPlayerDodgeWindow(); // 回避・ダッシュの速度と時間の調整
	void DrawAttackEditorWindows(); // Attack Editor / Attack Derivative Editor
	void DrawEnemyWindow(); // シーン内の敵一覧とHP
	void DrawCameraWorkWindow(); // GameCamera のカメラワーク調整
	void DrawStylishWindow(); // スタイリッシュランク
	void DrawHitEffectWindows(); // HitEffect / HitPostEffect
	void DrawTrainingWindow(); // トレーニングルームの操作と起動時の行き先
	void DrawActionGuideWindow(); // アクションガイドの調整とデバッグ表示
	void DrawCaveLightingWindow(); // 洞窟の埃・光の筋のデバッグ表示と GPU 処理時間

}

#endif // _DEBUG
