#include <cstdlib>
#include <limits>
#include <print>
#include <string_view>
#include <Window/Window.hpp>
#include <Renderer/Texture.hpp>
#include <Core/Math.hpp>
#include <Renderer/Renderer.hpp>
#include <Renderer/Font.hpp>
#include <Core/Time.hpp>
#include <Renderer/Camera.hpp>
#include <Window/Events.hpp>
#include <Core/Image.hpp>
#include <Core/IO.hpp>
#include <Importer/Mesh.hpp>
#include <Core/Error.hpp>

constexpr inline void EXITONERROR(Error& error) {
    if (error) {
        std::println(stderr, "ERROR: {}", error.msg);
        exit(EXIT_FAILURE);
    }
}

constexpr inline void LINUX_PATCH_0() {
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
}

int main(int argc, char* argv[]) {

    LINUX_PATCH_0();

    Error error;

    const WindowCreateInfo windowCreateInfo {
        .title = "6969",
        .size = {1920, 1080},
        .fullscreen = true,
        .resizable = false
    };

    Window window(windowCreateInfo, error);
    EXITONERROR(error);

    Surface* surface = window.GetSurface();

    Renderer renderer(surface);

    File fontFile({
            "Assets/Fonts/Comic-Regular.ttf", 
            FileOpenMode::READ
        }, error);
    EXITONERROR(error);

    auto fontBin = fontFile.Read();

    const FontCreateInfo fontCreateInfo {
        .view = fontBin,
        .size = 40
    };

    Font font(fontCreateInfo, error);
    EXITONERROR(error);

    Camera camera{};
    camera.position += camera.Up();

    EventHandler eventHandler{};

    File duckFile({"Assets/Models/Duck.bin", FileOpenMode::READ}, error);
    EXITONERROR(error);

    const auto duckBin = duckFile.Read();

    Mesh duckMesh({duckBin}, error);
    EXITONERROR(error);

    File duckTexFile({"Assets/Textures/duck.png", FileOpenMode::READ}, error);
    EXITONERROR(error);

    const auto duckTexBin = duckTexFile.Read();

    Image duckTexImg({duckTexBin}, error);
    EXITONERROR(error);

    Texture duckTex({duckTexImg});
    
    const auto fps_static = font.Rasterize("FPS:");

    const auto keyboards = font.Rasterize("Arrow Keys to move, A,D to rotate Camera :)");

    auto lastFrame = Clock::now();

    const auto size = surface->Size();
    const f32 aspect = static_cast<f32>(size.x) / size.y;
    const Mat4F projection = Perspective(
        std::numbers::pi_v<f32> / 3.0f,
        aspect,
        0.1f,
        100.0f
        );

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
        //const Mat4F model = RotateY(std::numbers::pi_v<f32> * 0.5f * angle);
        const Mat4F model = RotateY(0.0f);
        const Mat4F view = camera.View();
        const Mat4F transform = projection * view * model;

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
                        case KeyCode::A:
                            camera.yaw += std::numbers::pi_v<f32> * 0.1 * delta;
                            break;
                        case KeyCode::D:
                            camera.yaw -= std::numbers::pi_v<f32> * 0.1 * delta;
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
        
        renderer.DrawMesh(duckMesh, transform, duckTex);

        // Text draw always at end, need it :)
        renderer.DrawText(fps_static, {20, 20}, {255, 255, 255, 255});
        renderer.DrawText(fps_dynamic, {120, 20}, {252, 227, 3, 255});
        renderer.DrawText(keyboards, {20, 1000}, {255, 255, 255, 255});

        window.Update();
    }

}
