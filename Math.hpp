#pragma once
#include <cmath>
#include <algorithm>
#include <Types.hpp>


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

template<typename T>
struct Vec3 {
    T x{};
    T y{};
    T z{};

    template<typename U>
    explicit constexpr operator Vec3<U>() const noexcept {
        return {
            static_cast<U>(x),
            static_cast<U>(y),
            static_cast<U>(z)
        };
    }

    constexpr bool operator==(const Vec3&) const = default;

    constexpr Vec3 operator+(const Vec3& v) const noexcept {
        return {x + v.x, y + v.y, z + v.z};
    }

    constexpr Vec3 operator-(const Vec3& v) const noexcept {
        return {x - v.x, y - v.y, z - v.z};
    }

    constexpr Vec3& operator+=(const Vec3& v) noexcept {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    constexpr Vec3& operator-=(const Vec3& v) noexcept {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    constexpr Vec3 operator-() const noexcept {
        return {-x, -y, -z};
    }

    constexpr Vec3 operator+() const noexcept {
        return *this;
    }

    constexpr Vec3 operator*(T scalar) const noexcept {
        return {x * scalar, y * scalar, z * scalar};
    }

    friend constexpr Vec3 operator*(T scalar, const Vec3& v) noexcept {
        return v * scalar;
    }

    constexpr Vec3 operator/(T scalar) const noexcept {
        return {x / scalar, y / scalar, z / scalar};
    }

    constexpr Vec3 operator*(const Vec3& v) const noexcept {
        return {x * v.x, y * v.y, z * v.z};
    }

    constexpr Vec3 operator/(const Vec3& v) const noexcept {
        return {x / v.x, y / v.y, z / v.z};
    }

    constexpr Vec3& operator*=(T scalar) noexcept {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    constexpr Vec3& operator/=(T scalar) noexcept {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }
};

using Vec3F = Vec3<f32>;
using Vec3D = Vec3<f64>;
using Vec3I = Vec3<i32>;
using Vec3U = Vec3<u32>;

template<typename T>
struct Vec4 {
    T x{};
    T y{};
    T z{};
    T w{};

    constexpr Vec4() noexcept = default;

    constexpr Vec4(T x, T y, T z, T w) noexcept
        : x(x), y(y), z(z), w(w) {}

    constexpr Vec4(const Vec3<T>& v, T w) noexcept
        : x(v.x), y(v.y), z(v.z), w(w) {}

    constexpr Vec3<T> xyz() const noexcept {
        return {x, y, z};
    }

    template<typename U>
    explicit constexpr operator Vec4<U>() const noexcept {
        return {
            static_cast<U>(x),
            static_cast<U>(y),
            static_cast<U>(z),
            static_cast<U>(w)
        };
    }

    constexpr bool operator==(const Vec4&) const = default;

    constexpr Vec4 operator+() const noexcept {
        return *this;
    }

    constexpr Vec4 operator-() const noexcept {
        return {-x, -y, -z, -w};
    }

    constexpr Vec4 operator+(const Vec4& v) const noexcept {
        return {x + v.x, y + v.y, z + v.z, w + v.w};
    }

    constexpr Vec4 operator-(const Vec4& v) const noexcept {
        return {x - v.x, y - v.y, z - v.z, w - v.w};
    }

    constexpr Vec4 operator*(const Vec4& v) const noexcept {
        return {x * v.x, y * v.y, z * v.z, w * v.w};
    }

    constexpr Vec4 operator/(const Vec4& v) const noexcept {
        return {x / v.x, y / v.y, z / v.z, w / v.w};
    }

    constexpr Vec4 operator*(T s) const noexcept {
        return {x * s, y * s, z * s, w * s};
    }

    constexpr Vec4 operator/(T s) const noexcept {
        return {x / s, y / s, z / s, w / s};
    }

    friend constexpr Vec4 operator*(T s, const Vec4& v) noexcept {
        return v * s;
    }

    constexpr Vec4& operator+=(const Vec4& v) noexcept {
        x += v.x;
        y += v.y;
        z += v.z;
        w += v.w;
        return *this;
    }

    constexpr Vec4& operator-=(const Vec4& v) noexcept {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        w -= v.w;
        return *this;
    }

    constexpr Vec4& operator*=(const Vec4& v) noexcept {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        w *= v.w;
        return *this;
    }

    constexpr Vec4& operator/=(const Vec4& v) noexcept {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        w /= v.w;
        return *this;
    }

    constexpr Vec4& operator*=(T s) noexcept {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
        return *this;
    }

    constexpr Vec4& operator/=(T s) noexcept {
        x /= s;
        y /= s;
        z /= s;
        w /= s;
        return *this;
    }
};

using Vec4F = Vec4<f32>;
using Vec4D = Vec4<f64>;
using Vec4I = Vec4<i32>;
using Vec4U = Vec4<u32>;

template<typename T>
struct Mat4 {
    T data[16]{};

    constexpr T& operator[](size_t row, size_t col) noexcept {
        return data[row * 4 + col];
    }

    constexpr const T& operator[](size_t row, size_t col) const noexcept {
        return data[row * 4 + col];
    }

    constexpr bool operator==(const Mat4&) const = default;

    static constexpr Mat4 Identity() noexcept {
        return {{
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        }};
    }

    constexpr Vec4<T> operator*(const Vec4<T>& v) const noexcept {
        return {
            data[0]  * v.x + data[1]  * v.y + data[2]  * v.z + data[3]  * v.w,
            data[4]  * v.x + data[5]  * v.y + data[6]  * v.z + data[7]  * v.w,
            data[8]  * v.x + data[9]  * v.y + data[10] * v.z + data[11] * v.w,
            data[12] * v.x + data[13] * v.y + data[14] * v.z + data[15] * v.w
        };
    }

    constexpr Mat4 operator*(const Mat4& other) const noexcept {
        Mat4 result{};

        for (size_t row = 0; row < 4; ++row) {
            for (size_t col = 0; col < 4; ++col) {
                for (size_t k = 0; k < 4; ++k) {
                    result[row, col] +=
                        (*this)[row, k] * other[k, col];
                }
            }
        }

        return result;
    }

    constexpr Mat4& operator*=(const Mat4& other) noexcept {
        *this = *this * other;
        return *this;
    }
};

using Mat4F = Mat4<f32>;
using Mat4D = Mat4<f64>;

struct Vertex2D {
    Vec2F position{};
    Color color{255, 255, 255, 255};
    Vec2F uv{};
    f32 depth{};
    f32 invW;
};

struct Vertex3D {
    Vec3F position{};
    Color color{255, 255, 255, 255};
    Vec2F uv{};
};

struct ClipVertex {
    Vec4F position{};
    Color color{};
    Vec2F uv{};
    f32 invW{};
};

using ClipBuffer = std::array<ClipVertex, 9>;

constexpr inline Vec2I NDCToScreen(const Vec2I size, const Vec2F point) {
    return Vec2I(
        (1.0 + point.x) * 0.5 * size.x,
        (1.0 - point.y) * 0.5 * size.y
    );
}

// Returns the area of triangle * 2 + the sign tells the side of c from the edge
constexpr inline f32 EdgeFunction(const Vec2F a, const Vec2F b, const Vec2F p) {
    const auto ab = b - a;
    const auto ap = p - a ;

    return ap.x * ab.y - ap.y * ab.x;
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

constexpr inline Vec2F Lerp(Vec2F a, Vec2F b, f32 t) {
    return {
        std::lerp(a.x, b.x, t),
        std::lerp(a.y, b.y, t)
    };
}


template<typename T>
constexpr T Dot(const Vec3<T>& a, const Vec3<T>& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template<typename T>
constexpr Vec3<T> Cross(const Vec3<T>& a, const Vec3<T>& b) noexcept {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

template <typename T>
constexpr T LengthSquared(const Vec3<T>& v) noexcept {
    return Dot(v, v);
}

template<std::floating_point T>
inline constexpr T Length(const Vec3<T>& v) noexcept {
    return std::sqrt(LengthSquared(v));
}

template<std::floating_point T>
inline constexpr Vec3<T> Normalize(const Vec3<T>& v) noexcept {
    const T length = Length(v);

    if (length == T{0})
        return {};

    return v / length;
}

template<std::floating_point T>
inline T Distance(const Vec3<T>& a, const Vec3<T>& b) noexcept {
    return Length(a - b);
}

template<typename T>
constexpr T DistanceSquared(
    const Vec3<T>& a,
    const Vec3<T>& b) noexcept
{
    return LengthSquared(a - b);
}

template<std::floating_point T>
constexpr Vec3<T> Lerp(
    const Vec3<T>& a,
    const Vec3<T>& b,
    T t) noexcept
{
    return a + (b - a) * t;
}

template<typename T>
constexpr Mat4<T> Translate(const Vec3<T>& v) noexcept {
    return {{
        1, 0, 0, v.x,
        0, 1, 0, v.y,
        0, 0, 1, v.z,
        0, 0, 0, 1
    }};
}

template<typename T>
constexpr Mat4<T> Scale(const Vec3<T>& v) noexcept {
    return {{
        v.x, 0,   0,   0,
        0,   v.y, 0,   0,
        0,   0,   v.z, 0,
        0,   0,   0,   1
    }};
}

template<std::floating_point T>
Mat4<T> RotateX(T angle) noexcept {
    const T c = std::cos(angle);
    const T s = std::sin(angle);

    return {{
        1, 0,  0, 0,
        0, c, -s, 0,
        0, s,  c, 0,
        0, 0,  0, 1
    }};
}
template<std::floating_point T>
Mat4<T> RotateY(T angle) noexcept {

    const T c = std::cos(angle);
    const T s = std::sin(angle);

    return {{
        c, 0, s, 0,
        0, 1, 0, 0,
        -s, 0, c, 0,
        0, 0, 0, 1
    }};
}

template<std::floating_point T>
Mat4<T> RotateZ(T angle) noexcept {
    const T c = std::cos(angle);
    const T s = std::sin(angle);

    return {{
        c, -s, 0, 0,
        s,  c, 0, 0,
        0,  0, 1, 0,
        0,  0, 0, 1
    }};
}

template<std::floating_point T>
Mat4<T> Rotate(const Vec3<T>& angles) noexcept {
    return RotateZ(angles.z) * RotateY(angles.y) * RotateX(angles.x);
}

template<std::floating_point T>
Mat4<T> Perspective(T fov, T aspect, T nearPlane, T farPlane) noexcept {
    const T f = T{1} / std::tan(fov / T{2});

    const T a = (farPlane + nearPlane) / (nearPlane - farPlane);
    const T b = (T{2} * farPlane * nearPlane) / (nearPlane - farPlane);

    return {
        f / aspect, 0, 0, 0,
        0,          f, 0, 0,
        0,          0, a, b,
        0,          0, -1, 0
    };
}

template<typename T>
constexpr T Dot(const Vec4<T>& a, const Vec4<T>& b) noexcept {
    return a.x * b.x +
           a.y * b.y +
           a.z * b.z +
           a.w * b.w;
}

template<std::floating_point T>
constexpr Vec4<T> Lerp(
    const Vec4<T>& a,
    const Vec4<T>& b,
    T t) noexcept
{
    return a + (b - a) * t;
}

template<std::floating_point T>
Mat4<T> LookAt(
    const Vec3<T>& eye,
    const Vec3<T>& target,
    const Vec3<T>& worldUp) noexcept {
    const Vec3<T> forward = Normalize(target - eye);
    const Vec3<T> right = Normalize(Cross(forward, worldUp));
    const Vec3<T> up = Cross(right, forward);

    return {{
        right.x,    right.y,    right.z,    -Dot(right, eye),
        up.x,       up.y,       up.z,       -Dot(up, eye),
        -forward.x, -forward.y, -forward.z, Dot(forward, eye),
        0,          0,          0,          1
    }};
}
