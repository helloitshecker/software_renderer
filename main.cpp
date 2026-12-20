#include <Window.hpp>
#include <cstdlib>
#include <print>
#include <string_view>
#include <Math.hpp>
#include <vector>
#include <Renderer.hpp>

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

    while (!window.ShouldClose()) {
        renderer.Clear({0, 0, 0, 255});
        renderer.DrawPolygon(vertices, indices, Renderer::RasterMode::FILL);
        window.Update();
    }

}
