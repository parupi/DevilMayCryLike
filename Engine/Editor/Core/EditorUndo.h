#pragma once
#ifdef _DEBUG

#include <string>

class Object3d;

/// <summary>
/// エディタの取り消し／やり直し(トランスフォームの変更だけ)
/// </summary>
namespace EditorUndo {

	/// <summary>変更前の値を控える。同じオブジェクトで二重に呼んでも最初の1回だけ効く</summary>
	void BeginTransformEdit(Object3d* object);

	/// <summary>変更を確定して履歴に積む</summary>
	void EndTransformEdit(Object3d* object);

	/// <summary>Begin したけれど確定しないとき（ドラッグの取り消しなど）</summary>
	void AbortTransformEdit();

	bool CanUndo();
	bool CanRedo();
	void Undo();
	void Redo();

	/// <summary>履歴を捨てる</summary>
	void Clear();

	/// <summary>直前の操作の説明</summary>
	const std::string& GetUndoLabel();
	const std::string& GetRedoLabel();

	/// <summary>Editメニューの中身</summary>
	void DrawMenu();

	/// <summary>Ctrl+Z / Ctrl+Y。EditorMenuBar から呼ぶ</summary>
	void HandleShortcuts();

}

#endif // _DEBUG
