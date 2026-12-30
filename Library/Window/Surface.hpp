#pragma once
#include <Core/Types.hpp>
#include <Core/Math.hpp>
#include <SDL3/SDL_surface.h>
#include <assert.h>

struct Surface {
    SDL_Surface* surface;

    Surface(SDL_Surface* surface) : surface(surface) {}

    Color* GetPixelAt(int x, int y) {
        assert(x >= 0 && x < surface->w && y >= 0 && y < surface->h);
        return &reinterpret_cast<Color*>(surface->pixels)[surface->w * y + x];
    }

    Color* operator[](int x, int y) {
        return GetPixelAt(x, y);
    }

    void SetPixel(const Vec2I pos, const Color color) {
        assert(pos.x >= 0 && pos.x < surface->w && pos.y >= 0 && pos.y < surface->h);
        reinterpret_cast<Color*>(surface->pixels)[surface->w * pos.y + pos.x] = color.toBGRA();
    }

    const Vec2I Size() const {
        return {surface->w, surface->h};
    }
};
