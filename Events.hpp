#pragma once
#include <SDL3/SDL_events.h>
#include <Math.hpp>
#include <Types.hpp>
#include <vector>
#include <KeyCodes.hpp>

enum class EventType {
    WINDOW_CLOSE,
    KEY_DOWN,
    KEY_UP,
    MOUSE_DOWN,
    MOUSE_UP,
    MOUSE_MOVE
};

enum class MouseCode : u32 {
    LEFT     = 1,
    MIDDLE   = 2,
    RIGHT    = 3,
    X1       = 4,
    X2       = 5,
};

union EventData {
    Vec2F mousePos;
    Vec2F mouseVec;
    KeyCode keyCode;

};

struct Event {
    EventType type{};
    EventData data{};
    EventData datanext{};
};

class EventHandler {
    std::vector<Event> events;

public:
    PointerWithLength<Event> Parse(SDL_Event* sdl_event);
};
