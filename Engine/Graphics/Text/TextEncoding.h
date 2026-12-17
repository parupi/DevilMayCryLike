#pragma once
#include <string>
#include <string_view>

/// <summary>
/// UTF-8 の文字列をコードポイントの並びへ直す
/// </summary>
std::u32string DecodeUtf8(std::string_view text);
