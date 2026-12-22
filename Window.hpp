#pragma once
#include <string>
#include <Types.hpp>
#include <Surface.hpp>
#include <Events.hpp>

class Window {
    void* window;
    void* surface;
    Surface* surobj = nullptr;

    bool shouldClose = false;

public:
    Window(const std::string& title, Vec2I size);

    bool Create();
    Surface* GetSurface();
    void Update();

    Vec2I Size();
};
