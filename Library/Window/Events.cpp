#include "Events.hpp"

PointerWithLength<Event> EventHandler::Parse(SDL_Event* sdl_event) {
    events.clear();
    if (!sdl_event) return {nullptr, 0};

    while (SDL_PollEvent(sdl_event)) {
        switch (sdl_event->type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            events.push_back({
                EventType::WINDOW_CLOSE
            });
            break;
        case SDL_EVENT_KEY_DOWN:
            events.push_back({
                EventType::KEY_DOWN,
                {.keyCode = static_cast<KeyCode>(sdl_event->key.key)}
            });
            break;
        case SDL_EVENT_KEY_UP:
            events.push_back({
                EventType::KEY_UP,
                {.keyCode = static_cast<KeyCode>(sdl_event->key.key)}
            });
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            events.push_back({
                sdl_event->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? EventType::MOUSE_DOWN : EventType::MOUSE_UP,
                {.mousePos = {sdl_event->button.x, sdl_event->button.y}}
            });
            break;
        case SDL_EVENT_MOUSE_MOTION:
            events.push_back({
            .type = EventType::MOUSE_MOVE,
            .data      = {sdl_event->motion.x, sdl_event->motion.y},
            .datanext  = {sdl_event->motion.xrel, sdl_event->motion.yrel}
           });
            break;
        }
    }
    return {events.data(), events.size()};
}
