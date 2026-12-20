#include <Window.hpp>
#include <cstdlib>
#include <print>
#include <string_view>
#include <Math.hpp>
#include <vector>
#include <Renderer.hpp>
#include <Font.hpp>
#include <Time.hpp>

const std::vector<Vertex2D> vertices {
    {{ 0.0f,  0.9f}, {255,   0,   0, 255}},
    {{-0.9f, -0.9f}, {  0, 255,   0, 255}},
    {{ 0.9f, -0.9f}, {  0,   0, 255, 255}}
};

const std::vector<u32> indices {
    0, 1, 2
};

// const std::vector<Vertex2D> vertices {
//     { 0.000,  0.000}, // Centre
//     { 0.000,  0.900},
//     { 0.206,  0.283},
//     { 0.856,  0.278},
//     { 0.333, -0.108},
//     { 0.529, -0.728},
//     { 0.000, -0.350},
//     {-0.529, -0.728},
//     {-0.333, -0.108},
//     {-0.856,  0.278},
//     {-0.206,  0.283}
// };

// const std::vector<u32> indices {
//     0,  2,  1,
//     0,  3,  2,
//     0,  4,  3,
//     0,  5,  4,
//     0,  6,  5,
//     0,  7,  6,
//     0,  8,  7,
//     0,  9,  8,
//     0, 10,  9,
//     0,  1, 10
// };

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
        exit(-1);
    }

    Surface* surface = window.GetSurface();

    Renderer renderer(surface);

    Font font{};
    if (!font.Load("../../Roboto-Regular.ttf", 16)) {
        std::println(stderr, "Failed to load font file!");
    }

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

    f32 angle = 0.0f;
    std::vector<Vertex2D> transformed = vertices;

    while (!window.ShouldClose()) {

        const auto notLastFrame = Clock::now();
        const f32 delta = std::chrono::duration<f32>(notLastFrame - lastFrame).count();
        lastFrame = notLastFrame;

        const f32 fps = 1.0f / delta;
        const auto fps_dynamic = font.Rasterize(std::format("{:.2f}", fps));



        angle += delta;
        const Mat4F model = Translate(Vec3F{0, 0, -3}) * RotateY(angle) * RotateX(angle * 0.5f);
        const Mat4F mvp = projection * model;

        for (u64 i = 0; i < vertices.size(); i++) {
            const auto& v = vertices[i];

            const Vec4F clip = mvp * Vec4F(v.position.x,
                v.position.y,
                0.0f,
                1.0f
            );

            const Vec3F ndc = clip.xyz() / clip.w;

            transformed[i].position = {
                ndc.x,
                ndc.y
            };
        }


        renderer.Clear({0, 0, 0, 255});
        renderer.DrawPolygon(transformed, indices, Renderer::RasterMode::FILL);


        // Text draw always at end, need it :)
        renderer.DrawText(fps_static, {20, 20}, {255, 255, 255, 255});
        renderer.DrawText(fps_dynamic, {60, 20}, {252, 227, 3, 255});
        window.Update();
    }

}
