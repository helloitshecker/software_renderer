#pragma once
#include <Types.hpp>
#include <Math.hpp>

struct Texture {
    i32 w{};
    i32 h{};
    Color* data;

    const Color& operator[](const i32 x, const i32 y) const {
        assert(x >= 0 && x < w && y >= 0 && y < h);
        return data[y*w+x];
    }

    const Color& operator[](const Vec2I& pos) const {
        assert(pos.x >= 0 && pos.x < w && pos.y >= 0 && pos.y < h);
        return data[pos.y*w+pos.x];
    }
};
