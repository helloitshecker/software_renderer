#pragma once
#include <Window/Surface.hpp>
#include <Core/Types.hpp>
#include <Core/Math.hpp>
#include <Renderer/Font.hpp>
#include <vector>
#include <limits>
#include <Importer/Mesh.hpp>
#include <Renderer/Texture.hpp>

class Renderer {
private:
    Surface* surface = nullptr;

    std::vector<f32> depthBuffer;
    std::vector<Texture> textures;

public:
    enum class RasterMode {
        LINES,
        FILL
    };

    Renderer(Surface* surface) : surface(surface) {
        const auto size = surface->Size();
        depthBuffer.resize(static_cast<u64>(size.x) * size.y, std::numeric_limits<f32>::infinity());
    }

    void Clear(const Color color);
    void Update();
    void DrawLine(Vertex2D a, Vertex2D b);
    void FillTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const Texture& texture);
    void DrawTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const RasterMode mode, const Texture& texture);
    void DrawText(const TextBitmap& text, const Vec2I position, const Color color);
    void DrawMesh(const Mesh& mesh, const Mat4F& transform, const Texture& texture);
};
