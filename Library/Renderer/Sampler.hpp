#pragma once
#include <Core/Types.hpp>
#include <Core/Math.hpp>
#include <Renderer/Texture.hpp>

enum class TextureFilterMode {
    NEAREST,
    LINEAR
};

enum class TextureWrapMode {
    REPEAT,
    MIRRORED_REPEAT,
    CLAMP_TO_EDGE,
    CLAMP_TO_BORDER
};

struct Sampler {
    TextureFilterMode filterMode;
    TextureWrapMode wrapModeU;
    TextureWrapMode wrapModeV;

private:
    constexpr f32 WrapRepeat(const f32 u) {
        return u-std::floor(u);
    }

    constexpr f32 WrapMirroredRepeat(const f32 u) {
        const f32 t = std::abs(std::fmod(u, 2.0f));
        return t <= 1.0f ? t : 2.0f - t;
    }

    constexpr f32 WrapClampToEdge(const f32 u) {
        return u<0.0f ? -1 * std::clamp(u, 0.0f, 1.0f) : std::clamp(u, 0.0f, 1.0f); 
    }

    constexpr f32 WrapClampToBorder(const f32 u) {
        return std::abs(u) > 1.0f ? 0.0f : u;    
    }

    constexpr const Color& FilterNearest(const Texture& texture, const Vec2F uv) {
        const Vec2I texel = {
            static_cast<i32>(texture.w * uv.x),
            static_cast<i32>(texture.h * uv.y)
        };

        return texture[texel];
    }

    constexpr const Color FilterLinear(const Texture& texture, Vec2F uv) const {
        const f32 x = uv.x * texture.w - 0.5f;
        const f32 y = uv.y * texture.h - 0.5f;

        const i32 x0 = static_cast<i32>(std::floor(x));
        const i32 y0 = static_cast<i32>(std::floor(y));
        const i32 x1 = x0 + 1;
        const i32 y1 = y0 + 1;

        const f32 tx = x - x0;
        const f32 ty = y - y0;

        const Color a = texture[x0, y0];
        const Color b = texture[x1, y0];
        const Color c = texture[x0, y1];
        const Color d = texture[x1, y1];

        const auto interpolate = [tx, ty](u8 a, u8 b, u8 c, u8 d) {
            const f32 top = std::lerp<f32>(f32(a), f32(b), tx);
            const f32 bottom = std::lerp<f32>(f32(c), f32(d), tx);

            return static_cast<u8>(
                std::round(std::lerp(top, bottom, ty))
            );
        };

        return {
            interpolate(a.r, b.r, c.r, d.r),
            interpolate(a.g, b.g, c.g, d.g),
            interpolate(a.b, b.b, c.b, d.b),
            interpolate(a.a, b.a, c.a, d.a)
        };
    }
public:
    constexpr const Color Sample(const Texture& texture, const Vec2F& uv) {
        Vec2F uvafterwrapping {};

        switch (wrapModeU) {
            case TextureWrapMode::REPEAT:           uvafterwrapping.x = WrapRepeat          (uv.x); break;
            case TextureWrapMode::MIRRORED_REPEAT:  uvafterwrapping.x = WrapMirroredRepeat  (uv.x); break;
            case TextureWrapMode::CLAMP_TO_BORDER:  uvafterwrapping.x = WrapClampToBorder   (uv.x); break;
            case TextureWrapMode::CLAMP_TO_EDGE:    uvafterwrapping.x = WrapClampToEdge     (uv.x); break;
        }
        switch (wrapModeV) {
            case TextureWrapMode::REPEAT:           uvafterwrapping.y = WrapRepeat          (uv.y); break;
            case TextureWrapMode::MIRRORED_REPEAT:  uvafterwrapping.y = WrapMirroredRepeat  (uv.y); break;
            case TextureWrapMode::CLAMP_TO_BORDER:  uvafterwrapping.y = WrapClampToBorder   (uv.y); break;
            case TextureWrapMode::CLAMP_TO_EDGE:    uvafterwrapping.y = WrapClampToEdge     (uv.y); break;
        }
        
        switch (filterMode) {
            case TextureFilterMode::NEAREST:
                return FilterNearest(texture, uvafterwrapping);
                break;
            case TextureFilterMode::LINEAR:
                return FilterLinear(texture, uvafterwrapping);
                break;
        }
    
        return {};
    }
};
