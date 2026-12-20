#include "Renderer.hpp"
#include <SDL3/SDL.h>
#include <cmath>
#include <Math.hpp>

void Renderer::Clear(const Color color) {
    SDL_ClearSurface(surface->surface, color.r, color.g, color.b, color.a);
}

void Renderer::Update() {

}

void Renderer::DrawLine(const Vertex2D a, const Vertex2D b) {
    Vec2I p0 = static_cast<Vec2I>(a.position);
    const Vec2I p1 = static_cast<Vec2I>(b.position);

    const i32 dx = std::abs(p1.x - p0.x);
    const i32 dy = -std::abs(p1.y - p0.y);

    const i32 sx = p0.x < p1.x ? 1 : -1;
    const i32 sy = p0.y < p1.y ? 1 : -1;

    i32 err = dx + dy;

    const i32 steps = std::max(dx, -dy);
    const f32 invSteps = steps ? 1.0f / steps : 0.0f;

    i32 step = 0;

    while (true) {
        surface->SetPixel(p0, Lerp(a.color, b.color, step * invSteps));

        if (p0 == p1) break;

        const i32 e2 = 2 * err;

        if (e2 >= dy) {
            err += dy;
            p0.x += sx;
        }

        if (e2 <= dx) {
            err += dx;
            p0.y += sy;
        }

        step++;
    }
}

void Renderer::FillTriangle(Vertex2D a, Vertex2D b, Vertex2D c) {
    const auto size = surface->Size();
    if (EdgeFunction(a.position, b.position, c.position) == 0.0f) return;

    const int minX = std::max(0, static_cast<int>(std::floor(std::min({a.position.x,b.position.x,c.position.x}))));
    const int minY = std::max(0, static_cast<int>(std::floor(std::min({a.position.y,b.position.y,c.position.y}))));
    const int maxX = std::min(size.x - 1, static_cast<int>(std::ceil(std::max({a.position.x,b.position.x,c.position.x}))));
    const int maxY = std::min(size.y - 1, static_cast<int>(std::ceil(std::max({a.position.y,b.position.y,c.position.y}))));

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            if (IsPointInsideTriangle(a.position, b.position, c.position, {x + 0.5f, y + 0.5f})) {
                // TODO: Switch to interpolated color
                surface->SetPixel({x, y}, a.color);
            }
        }
    }
}

void Renderer::DrawTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const RasterMode mode) {
    const Vec2I size = surface->Size();

    // NDC -> SS
    a.position = static_cast<Vec2F>(NDCToScreen(size, a.position));
    b.position = static_cast<Vec2F>(NDCToScreen(size, b.position));
    c.position = static_cast<Vec2F>(NDCToScreen(size, c.position));

    switch (mode) {
    case Renderer::RasterMode::LINES:
        DrawLine(a, b);
        DrawLine(b, c);
        DrawLine(c, a);
        break;
    case Renderer::RasterMode::FILL:
        FillTriangle(a, b, c);
        break;
    }
}

void Renderer::DrawPolygon(const std::vector<Vertex2D>& vertices, const std::vector<u32>& indices, const RasterMode mode) {
    assert(indices.size() % 3 == 0);
    for (u64 i = 0; i < indices.size(); i+=3) {
        assert(indices[i] < vertices.size() && indices[i+1] < vertices.size() && indices[i+2] < vertices.size());
        DrawTriangle(vertices[indices[i]], vertices[indices[i+1]], vertices[indices[i+2]], mode);
    }
}