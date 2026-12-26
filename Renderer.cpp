#include "Renderer.hpp"
#include "Types.hpp"
#include <SDL3/SDL.h>
#include <cmath>
#include <Math.hpp>
#include <array>

static constexpr std::array<Vec4F, 6> clipPlanes {{
    {1, 0, 0, 1},
    {-1, 0, 0, 1},
    {0, 1, 0, 1},
    {0, -1, 0, 1},
    {0, 0, 1, 1},
    {0, 0, -1, 1},
}};

static ClipVertex Intersect(const ClipVertex& a,
                            const ClipVertex& b,
                            const f32 da,
                            const f32 db
                            ) {
    const f32 t = da / (da - db);

    return {
        Lerp(a.position, b.position, t),
        Lerp(a.color, b.color, t),
        Lerp(a.uv, b.uv, t)
    };
}

static u32 ClipAgainstPlane(const ClipBuffer& input, const u32 count, ClipBuffer& output, const Vec4F& plane) {
    if (count == 0) return 0;

    u32 outputCount = 0;

    ClipVertex previous = input[count-1];
    f32 previousDist = Dot(previous.position, plane);

    for (u32 i = 0; i < count; i++) {
        const ClipVertex& current = input[i];

        const f32 currentDist = Dot(current.position, plane);

        if ((previousDist > 0 && currentDist < 0) || (previousDist < 0 && currentDist > 0)) {
            output[outputCount++] = Intersect(
                previous,
                current,
                previousDist,
                currentDist);

        }

        if (currentDist >= 0)
            output[outputCount++] = current;

        previous = current;
        previousDist = currentDist;
    }

    return outputCount;
}

static u32 ClipTriangle(
    const ClipVertex& a,
    const ClipVertex& b,
    const ClipVertex& c,
    ClipBuffer& result) {
    ClipBuffer temporary{};

    result[0] = a;
    result[1] = b;
    result[2] = c;

    ClipBuffer* input = &result;
    ClipBuffer* output = &temporary;

    u32 count = 3;

    for (const auto& plane : clipPlanes) {
        count = ClipAgainstPlane(*input, count, *output, plane);

        if (count < 3) return 0;
        std::swap(input, output);
    }

    if (input != &result)
        std::copy_n(input->begin(), count, result.begin());

    return count;
}

static Vertex2D ProjectVertex(const ClipVertex& vertex) {
    const f32 invW = 1.0f / vertex.position.w;

    return {
        {
            vertex.position.x * invW,
            vertex.position.y * invW
        },
        vertex.color,
        vertex.uv,
        vertex.position.z * invW,
        invW
    };
}

static constexpr Color Barycentric(
    Color a, Color b, Color c,
    f32 u, f32 v, f32 w)
{
    // Cp = Ca * u + Cb * v + Cc * w
    const auto interpolate = [=](u8 x, u8 y, u8 z)
    {
        return static_cast<u8>(
            std::round(
                std::clamp(x*u + y*v + z*w, 0.0f, 255.0f)
            )
        );
    };

    return {
        interpolate(a.r, b.r, c.r),
        interpolate(a.g, b.g, c.g),
        interpolate(a.b, b.b, c.b),
        interpolate(a.a, b.a, c.a),
    };
}

static constexpr Vec2F Barycentric(Vec2F uv0, Vec2F uv1, Vec2F uv2, f32 a, f32 b, f32 c, f32 invWa, f32 invWb, f32 invWc) {
    const f32 sum = a*invWa + b*invWb + c*invWc;

    a = (a*invWa) / sum;
    b = (b*invWb) / sum;
    c = (c*invWc) / sum;

    const auto interpolate = [=](f32 x, f32 y, f32 z) {
        return x*a + y*b + z*c;
    };

    return {
        interpolate(uv0.x, uv1.x, uv2.x),
        interpolate(uv0.y, uv1.y, uv2.y),
    };
}

void Renderer::Clear(const Color color) {
    SDL_ClearSurface(surface->surface, color.r, color.g, color.b, color.a);
    std::fill(depthBuffer.begin(), depthBuffer.end(), std::numeric_limits<f32>::infinity());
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

void Renderer::FillTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const u64 textureID) {
    const auto size = surface->Size();
    if (EdgeFunction(a.position, b.position, c.position) == 0.0f) return;

    const f32 area = EdgeFunction(a.position, b.position, c.position);
    if (area <= 0.0f) return;
    const f32 invArea = 1.0f / area;

    const i32 minX = std::max(0, static_cast<i32>(std::floor(std::min({a.position.x,b.position.x,c.position.x}))));
    const i32 minY = std::max(0, static_cast<i32>(std::floor(std::min({a.position.y,b.position.y,c.position.y}))));
    const i32 maxX = std::min(size.x - 1, static_cast<i32>(std::ceil(std::max({a.position.x,b.position.x,c.position.x}))));
    const i32 maxY = std::min(size.y - 1, static_cast<i32>(std::ceil(std::max({a.position.y,b.position.y,c.position.y}))));

    for (i32 y = minY; y <= maxY; y++) {
        for (i32 x = minX; x <= maxX; x++) {
            // Gets to the center of the pixel
            const Vec2F p {x + 0.5f, y + 0.5f};

            // Edge function for 3 triangles PBC, PCA, PAB
            const f32 e0 = EdgeFunction(b.position, c.position, p);
            const f32 e1 = EdgeFunction(c.position, a.position, p);
            const f32 e2 = EdgeFunction(a.position, b.position, p);

            // Check in bound
            if (e0 < 0 || e1 < 0 || e2 < 0) continue;

            // Get how much area for each point in normalized form
            const f32 u = e0 * invArea;
            const f32 v = e1 * invArea;
            const f32 w = e2 * invArea;

            const f32 depth = a.depth * u + b.depth * v + c.depth * w;
            const u64 index = static_cast<u64>(y) * size.x + x;

            if (depth >= depthBuffer[index]) continue;

            depthBuffer[index] = depth;

            if (textureID == U64MAX) {
                const Color color = Barycentric(a.color, b.color, c.color, u, v, w);
                surface->SetPixel({x, y}, color);
            } else {
                const Vec2F texpos = Barycentric(a.uv, b.uv, c.uv, u, v, w, a.invW, b.invW, c.invW);
                // equivalent to GL_NEAREST
                const auto& texture = textures[textureID];
                Vec2I texposa = {
                    static_cast<i32>(texpos.x * texture.w),
                    static_cast<i32>(texpos.y * texture.h)
                };

                // GL_REPEAT
                if (texposa.x >= texture.w) texposa.x = 0;
                if (texposa.y >= texture.h) texposa.y = 0;
                surface->SetPixel({x, y}, texture[texposa]);
            }
        }
    }
}

void Renderer::DrawTriangle(Vertex2D a, Vertex2D b, Vertex2D c, const RasterMode mode, const u64 textureID) {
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
        FillTriangle(a, b, c, textureID);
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

void Renderer::DrawPolygon(const std::vector<Vertex3D>& vertices, const std::vector<u32>& indices, const Mat4F& mvp, const RasterMode mode, const u64 textureID) {
    assert(indices.size() % 3 == 0);

    std::vector<ClipVertex> transformed(vertices.size());

    for (u64 i = 0; i < vertices.size(); i++) {
        transformed[i] = {
            mvp * Vec4F(vertices[i].position, 1.0f),
            vertices[i].color,
            vertices[i].uv
        };
    }

    ClipBuffer clipped{};
    std::array<Vertex2D, 9> projected{};

    for (std::size_t i = 0; i < indices.size(); i += 3) {
        assert(indices[i]     < vertices.size());
        assert(indices[i + 1] < vertices.size());
        assert(indices[i + 2] < vertices.size());

        const auto& a = transformed[indices[i]];
        const auto& b = transformed[indices[i + 1]];
        const auto& c = transformed[indices[i + 2]];

        // Homogeneous clipping
        const u32 count = ClipTriangle(a, b, c, clipped);

        if (count < 3)
            continue;

        // Perspective division
        bool valid = true;

        for (u32 j = 0; j < count; ++j) {
            if (clipped[j].position.w <= 0.0f) {
                valid = false;
                break;
            }

            projected[j] = ProjectVertex(clipped[j]);
        }

        if (!valid)
            continue;

        // Triangulate the resulting convex polygon
        for (u32 j = 1; j + 1 < count; ++j) {
            DrawTriangle(
                projected[0],
                projected[j],
                projected[j + 1],
                mode,
                textureID
                );
        }
    }
}

void Renderer::DrawText(const TextBitmap& text, const Vec2I position, const Color color) {
    const Vec2I size = surface->Size();

    for (i32 y = 0; y < text.size.y; y++) {
        for (i32 x = 0;  x < text.size.x; x++) {
            const Vec2I pos {
                position.x + x,
                position.y + y
            };

            if (pos.x < 0 || pos.x >= size.x || pos.y < 0 || pos.y >= size.y) continue;

            const u8 coverage = text.pixels[y * text.size.x + x];
            if (!coverage || !color.a) continue;

            if (coverage == 255 && color.a == 255) {
                surface->SetPixel(pos, color);
                continue;
            }

            const f32 alpha = coverage * color.a / 65025.0f;

            Color result = Lerp(*surface->GetPixelAt(pos.x, pos.y), color, alpha);
            result.a = 255;

            surface->SetPixel(pos, result);
        }

    }
}


u64 Renderer::PushTexture(const Texture& texture) {
    textures.push_back(texture);
    return textures.size()-1;
}
