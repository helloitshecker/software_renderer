#pragma once
#include <string>
#include <Core/Types.hpp>
#include <Window/Surface.hpp>
#include <Window/Events.hpp>
#include <Core/Error.hpp>

struct WindowCreateInfo {
    std::string     title;
    Vec2I           size;
    bool            fullscreen;
    bool            resizable;
};

class Window {
    void* window;
    void* surface;
    Surface* surobj = nullptr;

public:
    Window(const WindowCreateInfo& createInfo, Error& error);

    Surface* GetSurface();
    void Update();

    Vec2I Size();
};
