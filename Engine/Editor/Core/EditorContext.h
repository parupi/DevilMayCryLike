#pragma once
#ifdef _DEBUG

#include "Core/EngineContext.h"

/// <summary>
/// エディタからエンジンの各サービスを引くための窓口(ポインタは必ず null チェックすること)
/// </summary>
namespace Editor {

	/// <summary>エンジン側のサービス一覧を渡す</summary>
	void SetContext(const EngineContext& context);

	/// <summary>SetContext が済んでいるか</summary>
	bool HasContext();

	/// <summary>
	/// サービス一覧を取る
	/// </summary>
	const EngineContext& Ctx();

}

#endif // _DEBUG
