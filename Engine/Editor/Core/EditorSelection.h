#pragma once
#ifdef _DEBUG

#include <string>

class Object3d;

/// <summary>
/// 今選んでいるもの(削除でぶら下がらないよう名前で持つ)
/// </summary>
namespace Editor {

	/// <summary>オブジェクトを選択する（空文字なら選択解除）</summary>
	void SelectObject(const std::string& name);

	/// <summary>選択を解除する</summary>
	void ClearObjectSelection();

	/// <summary>選択中のオブジェクト名</summary>
	const std::string& GetSelectedObjectName();

	/// <summary>その名前が今選択されているか</summary>
	bool IsObjectSelected(const std::string& name);

	/// <summary>
	/// 選択中のオブジェクトを引き直す
	/// </summary>
	Object3d* GetSelectedObject();

}

#endif // _DEBUG
