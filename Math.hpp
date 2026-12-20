#pragma once
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <Types.hpp>

using u8 	= std::uint8_t;
using u16 	= std::uint16_t;
using u32 	= std::uint32_t;
using u64 	= std::uint64_t;
using i8 	= std::int8_t;
using i16 	= std::int16_t;
using i32 	= std::int32_t;
using i64 	= std::int64_t;
using f32 	= float;
using f64 	= double;

template <typename T>
struct Vec2 {
    T x{};
    T y{};

    template<typename U>
    explicit constexpr operator Vec2<U>() const noexcept {
        return {
            static_cast<U>(x),
            static_cast<U>(y)
        };
    }

    constexpr Vec2 operator+(const Vec2& v) const {
        return {x + v.x, y + v.y};
    }

    constexpr Vec2 operator-(const Vec2& v) const {
        return {x - v.x, y - v.y};
    }

    constexpr Vec2 operator*(T scalar) const {
        return {x * scalar, y * scalar};
    }

    constexpr Vec2 operator/(T scalar) const {
        return {x / scalar, y / scalar};
    }

    constexpr bool operator==(const Vec2&) const = default;
};

using Vec2F = Vec2<f32>;
using Vec2D = Vec2<f64>;
using Vec2I = Vec2<i32>;
using Vec2U = Vec2<u32>;

struct Vertex2D {
    Vec2F position{};
    Color color{255, 255, 255, 255};
};

constexpr inline Vec2I NDCToScreen(const Vec2I size, const Vec2F point) {
    return Vec2I(
        (1.0 + point.x) * 0.5 * size.x,
        (1.0 - point.y) * 0.5 * size.y
    );
}

constexpr inline f32 EdgeFunction(const Vec2F a, const Vec2F b, const Vec2F p) {
    const auto ab = b - a;
    const auto ap = p - a ;

    return ap.x * ab.y - ap.y * ab.x;
}

constexpr inline bool IsPointInsideTriangle(const Vec2F a, const Vec2F b, const Vec2F c, const Vec2F p) {
    const f32 e0 = EdgeFunction(a, b, p);
    const f32 e1 = EdgeFunction(b, c, p);
    const f32 e2 = EdgeFunction(c, a, p);

    return (e0 >= 0 && e1 >= 0 && e2 >= 0) || (e0 <= 0 && e1 <= 0 && e2 <= 0);
}

constexpr inline Color Lerp(Color a, Color b, f32 t)
{
    t = std::clamp(t, 0.0f, 1.0f);

    return {
        static_cast<u8>(std::lerp(a.r, b.r, t) + 0.5f),
        static_cast<u8>(std::lerp(a.g, b.g, t) + 0.5f),
        static_cast<u8>(std::lerp(a.b, b.b, t) + 0.5f),
        static_cast<u8>(std::lerp(a.a, b.a, t) + 0.5f)
    };
}