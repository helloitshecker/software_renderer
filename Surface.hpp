#pragma once
#include <Types.hpp>
#include <SDL3/SDL_surface.h>
#include <assert.h>

struct Surface {
    SDL_Surface* surface;

    Surface(SDL_Surface* surface) : surface(surface) {}

    Color* operator[](int x, int y) {
        assert(x >= 0 && x < surface->w && y >= 0 && y < surface->h);
        return &reinterpret_cast<Color*>(surface->pixels)[surface->w * y + x];
    }

    const Vec2I Size() const {
        return {surface->w, surface->h};
    }
};
