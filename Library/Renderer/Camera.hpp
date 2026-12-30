#pragma once

#include <algorithm>
#include <numbers>
#include <cmath>
#include <Core/Math.hpp>

struct Camera {
    Vec3F position{0, 0, 3};
    Vec3F worldUp{0, 1, 0};

    f32 yaw = -std::numbers::pi_v<f32> / 2.0f;
    f32 pitch = 0.0f;

    f32 speed = 3.0f;
    f32 sensitivity = 0.002f;

    Vec3F Forward() const noexcept {
        return {
            std::cos(yaw) * std::cos(pitch),
            std::sin(pitch),
            std::sin(yaw) * std::cos(pitch)
        };
    }

    Vec3F Right() const noexcept {
        return Normalize(Cross(Forward(), worldUp));
    }

    Vec3F Up() const noexcept {
        return Cross(Right(), Forward());
    }

    Mat4F View() const noexcept {
        return LookAt(
            position,
            position + Forward(),
            worldUp
            );
    }

    void Rotate(f32 dx, f32 dy) noexcept {
        yaw += dx * sensitivity;
        pitch -= dy * sensitivity;

        constexpr f32 limit = 1.553343f; // 89 degrees

        pitch = std::clamp(pitch, -limit, limit);
    }
};
