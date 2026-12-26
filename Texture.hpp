#pragma once
#include <Types.hpp>
#include <Math.hpp>
#include <Image.hpp>

struct Texture {
    i32 w{};
    i32 h{};
    Color* data;

    Texture(const Image& img) : w(img.Get()->w), h(img.Get()->h), data(img.Get()->pixels) {}

    const Color& Get(i32 x, i32 y) const {
        if (x < 0)  x *= -1;
        if (y < 0)  y *= -1;
        if (x==w)   x = w-1;
        if (y==h)   y = h-1;
        assert(x >= 0 && x <= w && y >= 0 && y <= h);
        return data[y*w+x];
    }

    const Color& operator[](i32 x, i32 y) const {
        return Get(x, y);   
    }

    const Color& operator[](const Vec2I& pos) const {
        return Get(pos.x, pos.y);
    }
};

