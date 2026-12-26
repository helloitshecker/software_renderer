#pragma once
#include <Surface.hpp>
#include <Types.hpp>
#include <Math.hpp>
#include <Font.hpp>
#include <vector>
#include <limits>
#include <Texture.hpp>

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

    u64 PushTexture(const Texture& texture);

    void Clear(const Color color);
    void Update();
    void DrawLine(Vertex2D a, Vertex2D b);
    void FillTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const u64 textureID = U64MAX);
    void DrawTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const RasterMode mode, const u64 textureID = U64MAX);
    void DrawPolygon(const std::vector<Vertex2D>& vertices, const std::vector<u32>& indices, const RasterMode mode);
    void DrawPolygon(const std::vector<Vertex3D>& vertices, const std::vector<u32>& indices, const Mat4F& mvp, const RasterMode mode, const u64 textureID = U64MAX);
    void DrawText(const TextBitmap& text, const Vec2I position, const Color color);
};
