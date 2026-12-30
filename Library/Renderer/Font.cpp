#include "Font.hpp"
#include <freetype/freetype.h>

Font::~Font() {
    if (face) FT_Done_Face(face);
    if (library) FT_Done_FreeType(library);
}

Font::Font(const FontCreateInfo& createInfo, Error& error) {
    if (!createInfo.size) {
        error = Error("Invalid Font Size!");
        return;
    }
    if (!library && FT_Init_FreeType(&library)) {
        error = Error("Failed to initialize FreeType Library!");
        return;
    }

    FT_Face newFace{};
    if (FT_New_Memory_Face(library, createInfo.view.data(), static_cast<FT_Long>(createInfo.view.size()), 0, &newFace)) {
        error = Error("Failed to create Font Face!");
        return;
    }

    if (FT_Set_Pixel_Sizes(newFace, 0, createInfo.size)) {
        FT_Done_Face(newFace);
        error = Error("Failed to create glyph!");
        return;
    }

    if (face) FT_Done_Face(face);

    face = newFace;

    lineHeight = static_cast<i32>(face->size->metrics.height >> 6);

    // Render all printable characters into buffer
    for (u32 c = FirstChar; c <= LastChar; c++) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) return ;

        const auto slot = face->glyph;
        const auto& src = slot->bitmap;

        Glyph& glyph = glyphs[c - FirstChar];

        glyph.size = {
            static_cast<i32>(src.width),
            static_cast<i32>(src.rows)
        };

        glyph.bearing = {
            slot->bitmap_left,
            slot->bitmap_top
        };

        glyph.advance = static_cast<i32>(slot->advance.x >> 6);
        glyph.offset = static_cast<u32>(bitmap.size());

        if (!src.width || !src.rows) continue;
        if (src.pixel_mode != FT_PIXEL_MODE_GRAY) return ;

        const u8* row = src.buffer;

        if (src.pitch < 0)
            row -= static_cast<std::ptrdiff_t>(src.rows - 1) * src.pitch;

        for (u32 y = 0; y < src.rows; y++) {
            const u8* pixels = row + static_cast<std::ptrdiff_t>(y) * src.pitch;

            bitmap.insert(bitmap.end(), pixels, pixels + src.width);
        }
    }

    error = Error();
    return;
}

TextBitmap Font::Rasterize(std::string_view text) const {
    TextBitmap out{};

    if (text.empty()) return out;

    i32 minX = 0;
    i32 minY = 0;
    i32 maxX = 0;
    i32 maxY = 0;

    i32 penX = 0;

    for (unsigned char c : text) {
        if (c < FirstChar || c > LastChar) c = '?';

        const Glyph& glyph = GetGlyph(c);

        const i32 x = penX + glyph.bearing.x;
        const i32 y = -glyph.bearing.y;

        minX = std::min(minX, x);
        minY = std::min(minY, y);

        maxX = std::max(maxX, x + glyph.size.x);
        maxY = std::max(maxY, y + glyph.size.y);

        penX += glyph.advance;
    }

    maxX = std::max(maxX, penX);

    out.size = {
        maxX - minX,
        maxY - minY
    };

    out.pixels.resize(static_cast<u64>(out.size.x) * out.size.y, 0);

    penX = -minX;

    for (unsigned char c : text) {
        if (c < FirstChar || c > LastChar)
            c = '?';

        const Glyph& glyph = GetGlyph(c);

        const i32 originX = penX + glyph.bearing.x;
        const i32 originY = -minY - glyph.bearing.y;

        for (i32 y = 0; y < glyph.size.y; ++y) {
            for (i32 x = 0; x < glyph.size.x; ++x) {
                const u8 src = bitmap[
                    glyph.offset + y * glyph.size.x + x
                ];

                u8& dst = out.pixels[
                    static_cast<u64>(originY + y)
                        *out.size.x + originX + x
                ];

                dst = src + (dst * (255 - src) + 127) / 255;
            }
        }

        penX += glyph.advance;
    }

    return out;
}
