#pragma once
#include "Font.h"

#include <memory>
#include <string>
#include <unordered_map>

/// <summary>
/// フォントを名前で持っておく置き場
/// </summary>
class FontManager {
public:
	static FontManager& GetInstance();

	/// <summary>
	/// フォントを読み込む
	/// </summary>
	/// <param name="pixelHeight">焼くときの高さ(px)</param>
	Font* LoadFont(const std::string& name, const std::string& ttfPath, float pixelHeight, uint32_t atlasSize = 1024);

	/// <summary>読み込み済みのフォントを引く。無ければ nullptr</summary>
	Font* Find(const std::string& name);

	/// <summary>フォント名を指定しなかったときに使うフォントを決める</summary>
	void SetDefaultFont(const std::string& name);
	Font* GetDefaultFont() const { return defaultFont_; }

	/// <summary>
	/// 全フォントのアトラスを GPU へ上げ直す
	/// </summary>
	void FlushAtlases();

	void Finalize();

private:
	FontManager() = default;
	~FontManager() = default;
	FontManager(const FontManager&) = delete;
	FontManager& operator=(const FontManager&) = delete;

	std::unordered_map<std::string, std::unique_ptr<Font>> fonts_;
	Font* defaultFont_ = nullptr;
};
