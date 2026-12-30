#pragma once
#include <Core/Types.hpp>
#include <Core/Math.hpp>
#include <Core/Image.hpp>

struct TextureCreateInfo {
    Image& image;
};

struct Texture {
    i32 w;
    i32 h;
    std::span<Color> pixels;

    Texture(const TextureCreateInfo& createInfo) : 
        w(createInfo.image.w), 
        h(createInfo.image.h), 
        pixels(createInfo.image.pixels) {}

    const Color& Get(i32 x, i32 y) const {
        if (x < 0)  x *= -1;
        if (y < 0)  y *= -1;
        if (x==w)   x = w-1;
        if (y==h)   y = h-1;
        assert(x >= 0 && x <= w && y >= 0 && y <= h);
        return pixels[y*w+x];
    }

    const Color& operator[](i32 x, i32 y) const {
        return Get(x, y);   
    }

    const Color& operator[](const Vec2I& pos) const {
        return Get(pos.x, pos.y);
    }

    explicit operator bool() const {
        return pixels.size() != 0;
    }
};

