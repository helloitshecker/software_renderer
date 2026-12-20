#pragma once
#include <cstdint>

template<typename T>
struct Vec2 {
    T x;
    T y;

    Vec2 operator+(Vec2 vec) {
        return Vec2{x+vec.x, y+vec.y};
    }

    Vec2 operator-(Vec2 vec) {
        return Vec2{x-vec.x, y-vec.y};
    }

    T operator[](int i) {
        switch (i) {
            case 0: return x; break;
            case 1: return y; break;
        };

        return nullptr;
    }
};

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct Vertex {
    float x;
    float y;
    float z;

    Vertex(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Vertex2D {
    float x;
    float y;

    Vertex2D(float x, float y) : x(x), y(y) {}
    Vertex2D() : x(0.0), y(0.0) {}
};

using Vertex3D = Vertex;

using Triangle = Vertex2D[3];

using Vec2I = Vec2<int>;
using Vec2F = Vec2<float>;
using Vec2D = Vec2<double>;
using Vec2U = Vec2<unsigned>;