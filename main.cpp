#include "Texture.hpp"
#include <Window.hpp>
#include <cstdlib>
#include <print>
#include <string_view>
#include <Math.hpp>
#include <vector>
#include <Renderer.hpp>
#include <Font.hpp>
#include <Time.hpp>
#include <Camera.hpp>
#include <Events.hpp>
#include <Image.hpp>

/*
const std::vector<Vertex3D> vertices {
    // Back
    {{-0.5f, -0.5f, -0.5f}, {255,   0,   0, 255}}, // 0
    {{ 0.5f, -0.5f, -0.5f}, {  0, 255,   0, 255}}, // 1
    {{ 0.5f,  0.5f, -0.5f}, {  0,   0, 255, 255}}, // 2
    {{-0.5f,  0.5f, -0.5f}, {255, 255,   0, 255}}, // 3

    // Front
    {{-0.5f, -0.5f,  0.5f}, {255,   0, 255, 255}}, // 4
    {{ 0.5f, -0.5f,  0.5f}, {  0, 255, 255, 255}}, // 5
    {{ 0.5f,  0.5f,  0.5f}, {255, 255, 255, 255}}, // 6
    {{-0.5f,  0.5f,  0.5f}, {255, 128,   0, 255}}  // 7
};

const std::vector<u32> indices {
    4, 5, 6,  4, 6, 7, // Front
    1, 0, 3,  1, 3, 2, // Back
    0, 4, 7,  0, 7, 3, // Left
    5, 1, 2,  5, 2, 6, // Right
    3, 7, 6,  3, 6, 2, // Top
    0, 1, 5,  0, 5, 4  // Bottom
};
*/

/*
const std::vector<Vertex3D> vertices {
    {{0.0f, -0.5f, 0.0f}, {255, 255, 255}, {0.5f, 0.0f}},
    {{-0.5f, 0.5f, 0.0f}, {255, 255, 255}, {0.0f, 1.0f}},
    {{0.5f, 0.5f, 0.0f},  {255, 255, 255}, {1.0f, 1.0f}}
};
*/

const std::vector<Vertex3D> vertices {
    {{-0.5f, -0.5f, 0.0f}, {}, {0.0f, 0.0f}},
    {{0.5f, -0.5f, 0.0f},  {}, {1.0f, 0.0f}},
    {{0.5f, 0.5f, 0.0f},   {}, {1.0f, 1.0f}},
    {{-0.5f, 0.5f, 0.0f},  {}, {0.0f, 1.0f}},
};

const std::vector<u32> indices {
    0, 1, 2, 2, 3, 0
};

int main(int argc, char* argv[]) {
#ifdef __linux__
    // X11 aliases bare en_IN to ISO8859-1, which has no Compose table.
    const char* category = "LC_ALL";
    const char* locale = std::getenv(category);
    if (!locale || !*locale) {
        category = "LC_CTYPE";
        locale = std::getenv(category);
        if (!locale || !*locale) locale = std::getenv("LANG");
    }
    if (locale && std::string_view(locale) == "en_IN") {
        setenv(category, "C.UTF-8", 1);
    }
#endif
    Window window("Hello World", {640, 640});
    if (!window.Create()) {
        std::println(stderr, "Failed to create window!");
        exit(EXIT_FAILURE);
    }

    Surface* surface = window.GetSurface();

    Renderer renderer(surface);

    Font font{};
    if (!font.Load("Roboto-Regular.ttf", 40)) {
        std::println(stderr, "Failed to load font file!");
        exit(EXIT_FAILURE);
    }

    Camera camera{};
    camera.position += camera.Forward();

    EventHandler eventHandler{};

    const auto fps_static = font.Rasterize("FPS:");

    auto lastFrame = Clock::now();

    const auto size = surface->Size();
    const f32 aspect = static_cast<f32>(size.x) / size.y;
    const Mat4F projection = Perspective(
        std::numbers::pi_v<f32> / 3.0f,
        aspect,
        0.1f,
        100.0f
        );

    Image imgC("assets/textures/wall.jpg");
    const auto img = imgC.Get();
    if (!img) {
        std::println(stderr, "Couldn't load \"assets/textures/wall.jpg\"");
        exit(EXIT_FAILURE);
    }

    // Ik its low res but i thought this is more funny :)
    Image lowpolysmiley("assets/textures/lowpolysmiley.png");
    if (!lowpolysmiley.Get()) {
        std::println(stderr, "Couldn't load \"assets/textures/lowpolysmiley.png\"");
        exit(EXIT_FAILURE);
    }

    Texture imgTex{imgC};
    Texture lowpolysmileyTex{lowpolysmiley};

    const auto imgTexID = renderer.PushTexture(imgTex);
    const auto imgTexLowPolySmileyID = renderer.PushTexture(lowpolysmileyTex);

    f32 angle = 0.0f;    
    bool shouldClose = false;

    while (!shouldClose) {

        // Frame time calculation
        const auto notLastFrame = Clock::now();
        const f32 delta = std::chrono::duration<f32>(notLastFrame - lastFrame).count();
        lastFrame = notLastFrame;

        const f32 fps = 1.0f / delta;
        const auto fps_dynamic = font.Rasterize(std::format("{:.2f}", fps));

        // Calculation

        angle += delta;
        const Mat4F model = RotateY(std::numbers::pi_v<f32> * 0.5f * std::sin(angle));
        const Mat4F view = camera.View();
        const Mat4F mvp = projection * view * model;

        // Handle input
        SDL_Event event;
        const auto events = eventHandler.Parse(&event); 

        for (u64 i = 0; i < events.len; i++) {
            const auto& current = events[i];
            
            switch (current.type) {
                case EventType::WINDOW_CLOSE:
                    shouldClose = true;
                    break;
                case EventType::KEY_DOWN:
                    switch (current.data.keyCode) {
                        case KeyCode::UP:
                            camera.position += 10.0f * camera.Forward() * delta;
                            break;
                        case KeyCode::DOWN:
                            camera.position -= 10.0f * camera.Forward() * delta;
                            break;
                        case KeyCode::LEFT:
                            camera.position -= 10.0f * camera.Right() * delta;
                            break;
                        case KeyCode::RIGHT:
                            camera.position += 10.0f * camera.Right() * delta;
                            break;
                        default:
                            break;
                    }
                case EventType::KEY_UP:
                    break;
                case EventType::MOUSE_DOWN:
                    break;
                case EventType::MOUSE_UP:
                    break;
                case EventType::MOUSE_MOVE:
                    break;
            }
        }

        // Draw

        renderer.Clear({0, 0, 0, 255});
        renderer.DrawPolygon(vertices, indices, mvp, Renderer::RasterMode::FILL, imgTexLowPolySmileyID);

        // Text draw always at end, need it :)
        renderer.DrawText(fps_static, {20, 20}, {255, 255, 255, 255});
        renderer.DrawText(fps_dynamic, {100, 20}, {252, 227, 3, 255});

        window.Update();
    }

}
