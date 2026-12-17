#pragma once
#ifdef _DEBUG

// エディタを外から拡張するときは、このヘッダ1枚を include すれば足りる
#include "EditorContext.h"
#include "EditorLayout.h"
#include "EditorWindowRegistry.h"

#include <functional>

/// <summary>
/// エディタの駆動と拡張ポイント
/// </summary>
class Object3d;

namespace Editor {

	using DrawFunc = std::function<void()>;
	using InspectorSectionFunc = std::function<void(Object3d*)>;
	using DuplicateFunc = std::function<void(Object3d* source, Object3d* created)>;

	// 拡張ポイント

	/// <summary>
	/// 毎フレーム呼ばれる描画関数を足す
	/// </summary>
	void AddWindowDrawer(DrawFunc drawer, EditorWindow::Origin origin = EditorWindow::Origin::App);

	/// <summary>
	/// メニューバーに独自メニューを足す
	/// </summary>
	void AddMenu(const char* label, DrawFunc drawMenuBody);

	/// <summary>
	/// Inspector の末尾に項目を足す
	/// </summary>
	void AddInspectorSection(InspectorSectionFunc section);

	/// <summary>
	/// オブジェクトを複製したときに呼ばれる処理を足す
	/// </summary>
	void AddDuplicateHandler(DuplicateFunc handler);

	// AddLayoutPreset は EditorLayout.h で宣言している

	// 駆動（ImGuiManager から呼ぶ。ゲーム側が触る必要はない）

	/// <summary>保存済み設定の読み込みと、エンジン標準ウィンドウ／プリセットの登録</summary>
	void Initialize();

	/// <summary>設定の保存と後始末</summary>
	void Finalize();

	/// <summary>
	/// エディタ一式を描く(ImGui::NewFrame() の直後に1回だけ呼ぶ)
	/// </summary>
	void Draw();

	/// <summary>AddMenu で足されたメニューを描く</summary>
	void DrawExtraMenus();

	/// <summary>AddInspectorSection で足された項目を描く</summary>
	void DrawInspectorSections(Object3d* object);

	/// <summary>AddDuplicateHandler で足された処理を呼ぶ</summary>
	void NotifyObjectDuplicated(Object3d* source, Object3d* created);

}

#endif // _DEBUG
