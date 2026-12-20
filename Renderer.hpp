#pragma once
#include <Surface.hpp>
#include <Types.hpp>
#include <Math.hpp>
#include <Font.hpp>
#include <vector>

class Renderer {
private:
    Surface* surface = nullptr;

public:
    enum class RasterMode {
        LINES,
        FILL
    };

    Renderer(Surface* surface) : surface(surface) {}

    void Clear(const Color color);
    void Update();
    void DrawLine(Vertex2D a, Vertex2D b);
    void FillTriangle(Vertex2D a, Vertex2D b, Vertex2D c);
    void DrawTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const RasterMode mode);
    void DrawPolygon(const std::vector<Vertex2D>& vertices, const std::vector<u32>& indices, const RasterMode mode);
    void DrawText(const TextBitmap& text, const Vec2I position, const Color color);
};
