#include "Window.hpp"
#include <SDL3/SDL.h>
#include <string>

std::string window_title;
Vec2I window_size;


Window::Window(const std::string& title, Vec2I size) {
    if (!SDL_Init(SDL_INIT_VIDEO)) return;
    window_title = title;
    window_size = size;
}

bool Window::Create() {
    window = SDL_CreateWindow(window_title.c_str(), window_size.x, window_size.y, 0);
    if (!window) {
        SDL_Quit();
        return false;
    }

    surface = SDL_GetWindowSurface(static_cast<SDL_Window*>(window));
    if (!surface) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(window));
        SDL_Quit();
        return false;
    }



    return true;
}

Surface* Window::GetSurface() {
    if (surobj == nullptr) {
        surobj = new Surface(static_cast<SDL_Surface*>(surface));
    }

    return surobj;
}

bool Window::ShouldClose() {
    return shouldClose;
}

void Window::Update() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
                shouldClose = true;
                break;
        }
    }

    SDL_UpdateWindowSurface(static_cast<SDL_Window*>(window));
    // TODO: Change this ples
    // SDL_Delay(16);
}

Vec2I Window::Size() {
    Vec2I size {
        static_cast<SDL_Surface*>(surface)->w,
        static_cast<SDL_Surface*>(surface)->h
    };

    return size;
}