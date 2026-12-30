#include "Window.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <string>

Window::Window(const WindowCreateInfo& createInfo, Error& error) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        error = Error("Failed to initialize SDL!");
        return;
    }

    window = SDL_CreateWindow(createInfo.title.c_str(), createInfo.size.x, createInfo.size.y, createInfo.fullscreen?SDL_WINDOW_FULLSCREEN:0 | createInfo.resizable?SDL_WINDOW_RESIZABLE:0);
    if (!window) {
        SDL_Quit();
        error = Error("Failed to create window!");
        return;
    }

    surface = SDL_GetWindowSurface(static_cast<SDL_Window*>(window));
    if (!surface) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(window));
        SDL_Quit();
        error = Error("Couldn't create window surface!");
        return;
    }

    error = Error();
}

Surface* Window::GetSurface() {
    if (surobj == nullptr) {
        surobj = new Surface(static_cast<SDL_Surface*>(surface));
    }

    return surobj;
}

void Window::Update() {
    SDL_UpdateWindowSurface(static_cast<SDL_Window*>(window));
}

Vec2I Window::Size() {
    Vec2I size {
        static_cast<SDL_Surface*>(surface)->w,
        static_cast<SDL_Surface*>(surface)->h
    };

    return size;
}
