#include <Window.hpp>
#include <cstdlib>
#include <print>
#include <string_view>
#include <cmath>

enum class RenderType {
    LINES,
    FILL
};

const Vertex2D vertices[11] {
    { 0.000,  0.000}, // Centre
    { 0.000,  0.900},
    { 0.206,  0.283},
    { 0.856,  0.278},
    { 0.333, -0.108},
    { 0.529, -0.728},
    { 0.000, -0.350},
    {-0.529, -0.728},
    {-0.333, -0.108},
    {-0.856,  0.278},
    {-0.206,  0.283}
};

const uint32_t indices[30] {
    0,  2,  1,
    0,  3,  2,
    0,  4,  3,
    0,  5,  4,
    0,  6,  5,
    0,  7,  6,
    0,  8,  7,
    0,  9,  8,
    0, 10,  9,
    0,  1, 10
};

inline float EdgeFunction(
    const Vertex2D a,
    const Vertex2D b,
    const Vertex2D c)
{
    return (c.x-a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x);
}

inline bool IsPointInsideTriangle(
    const Vertex2D* triangle,
    const Vertex2D point)
{
    const float e0 = EdgeFunction(triangle[0], triangle[1], point);
    const float e1 = EdgeFunction(triangle[1], triangle[2], point);
    const float e2 = EdgeFunction(triangle[2], triangle[0], point);

    return (e0 >= 0 && e1 >= 0 && e2 >= 0) || (e0 <= 0 && e1 <= 0 && e2 <= 0);
}

inline Vertex2D NDCToScreen(const Vec2I size, const Vertex2D point) {
    return Vertex2D(
        (1.0 + point.x) * 0.5 * size.x,
        (1.0 + point.y) * 0.5 * size.y
    );
}

void FillTriangle(
    Surface& surface,
    const Vertex2D* triangle,
    const Color color)
{
    const auto size = surface.Size();

    if (EdgeFunction(triangle[0], triangle[1], triangle[2]) == 0.0f) return;

    const auto& a = triangle[0];
    const auto& b = triangle[1];
    const auto& c = triangle[2];

    const int minX = std::max(
        0,
        static_cast<int>(
            std::floor(
                std::min(
                        {
                        a.x,
                        b.x,
                        c.x
                        }
                    )
                )
            )
        );

    const int minY = std::max(
        0,
        static_cast<int>(
            std::floor(
                std::min(
                    {
                        a.y,
                        b.y,
                        c.y
                    }
                    )
                )
            )
        );

    const int maxX = std::min(
        size.x - 1,
        static_cast<int>(
            std::ceil(
                std::max(
                    {
                        a.x,
                        b.x,
                        c.x
                    }
                    )
                )
            )
        );

    const int maxY = std::min(
        size.y - 1,
        static_cast<int>(
            std::ceil(
                std::max(
                    {
                        a.y,
                        b.y,
                        c.y
                    }
                    )
                )
            )
        );

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            if (IsPointInsideTriangle(triangle, {x + 0.5f, y + 0.5f})) {
                *surface[x, y] = color;
            }
        }
    }
}

void RenderLine(
    Surface& surface,
    Vec2I p0,
    const Vec2I p1,
    const Color color)
{
    const int dx = std::abs(p1.x - p0.x);
    const int dy = -std::abs(p1.y - p0.y);

    const int sx = p0.x < p1.x ? 1 : -1;
    const int sy = p0.y < p1.y ? 1 : -1;

    int err = dx + dy;

    while (true) {
        *surface[p0.x, p0.y] = color;

        if (p0.x == p1.x && p0.y == p1.y) break;

        const int e2 = 2 * err;

        if (e2 >= dy) {
            err += dy;
            p0.x += sx;
        }
        if (e2 <= dx) {
            err += dx;
            p0.y += sy;
        }
    }
}

void RenderTriangle(
    Surface& surface,
    const Vertex2D* vertices,
    const RenderType renderType,
    const Color color)
{
    const Vec2I surfaceSize = surface.Size();
    Vec2I points[3];

    for (size_t i = 0; i < 3; i++) {
            const Vertex2D p = NDCToScreen(surfaceSize, vertices[i]);

        points[i] = {
                static_cast<int>(p.x),
                static_cast<int>(p.y)
            };
    }

    switch (renderType) {
    case RenderType::LINES:
        for (size_t i = 0; i < 3; i++) {
            RenderLine(
                surface,
                points[i],
                points[(i+1) % 3],
                color
            );
        }
        break;
    case RenderType::FILL:
        const Vertex2D tri[3] = {
            Vertex2D(points[0].x, points[0].y),
            Vertex2D(points[1].x, points[1].y),
            Vertex2D(points[2].x, points[2].y)
        };

        FillTriangle(surface, tri, color);
        break;
    }
}

void RenderPolygon(
    Surface& surface,
    const Triangle* triangles,
    const size_t size,
    const RenderType renderType,
    const Color color)
{
    for (size_t i = 0; i < size; i++) {
        RenderTriangle(surface, triangles[i], renderType, color);
    }
}

void RenderPolygon(
    Surface& surface,
    const Vertex2D* vertices,
    const uint32_t* indices,
    const size_t vertexCount,
    const size_t indexCount,
    const RenderType renderType,
    const Color color)
{

    assert(indexCount % 3 == 0);

    for (size_t i = 0; i < indexCount; i+=3) {
        assert(
            indices[i] < vertexCount &&
            indices[i+1] < vertexCount &&
            indices[i+2] < vertexCount
        );

        const Vertex2D localVertices[3] = {
            vertices[indices[i]],
            vertices[indices[i+1]],
            vertices[indices[i+2]]
        };

        RenderTriangle(surface, localVertices, renderType, color);
    }
}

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
    Window window("Hello World", {640, 480});
    if (!window.Create()) {
        std::println(stderr, "Failed to create window!");
        exit(-1);
    }

    Surface surface = *window.GetSurface();

    // Draw lines between two coordinates (GL_LINES)
    while (!window.ShouldClose()) {
        //RenderPolygon(surface, t1, 10, RenderType::LINES, {255, 255, 255, 255});
        RenderPolygon(surface, vertices, indices, 11, 30, RenderType::FILL, {255, 255, 255, 255});
        window.Update();
    }

}
