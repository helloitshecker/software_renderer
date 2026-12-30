#pragma once
#include "Core/IO.hpp"
#include "Core/Types.hpp"
#include <array>
#include <vector>
#include <string>
#include <cassert>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <Core/Math.hpp>
#include <Core/Error.hpp>

struct Glyph {
    u32 offset{};
    Vec2I size{};
    Vec2I bearing{};
    i32 advance{};
};

struct TextBitmap {
    std::vector<u8> pixels;
    Vec2I size{};
};

struct FontCreateInfo {
    BinaryView view;
    i32 size;
};

class Font {
    static constexpr u32 FirstChar = 32;
    static constexpr u32 LastChar = 126;
    static constexpr u32 GlyphCount = 95;

    std::array<Glyph, GlyphCount> glyphs{};
    std::vector<u8> bitmap;

    FT_Library library{};
    FT_Face face{};
    i32 lineHeight{};
public:
    ~Font();

    Font(const FontCreateInfo& createInfo, Error& error);
    TextBitmap Rasterize(std::string_view text) const;

    const Glyph& GetGlyph(const unsigned char c) const {
        assert(c >= FirstChar && c <= LastChar);
        return glyphs[c - FirstChar];
    }

    const u8* GetBitmap(const Glyph& glyph) const {
        return bitmap.data() + glyph.offset;
    }
};
