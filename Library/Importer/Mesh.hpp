#pragma once
#include <Core/Error.hpp>
#include <Core/Types.hpp>
#include <Core/Math.hpp>
#include <Core/IO.hpp>
#include <vector>
#include <cstring>

constexpr i64 CURRENT_MESH_BIN_VERSION = 1;

struct MeshV1Header_T {
    i64 magic;
    i64 version;
    i64 vertexCount;
    i64 indexCount;
};

static_assert(sizeof(MeshV1Header_T) == 32);
static_assert(sizeof(Vec3F) == 12);
static_assert(sizeof(Vec2F) == 8);

struct MeshCreateInfo {
    BinaryView view;
};

struct Mesh {
    std::vector<Vec3F> vertices;
    std::vector<Vec2F> uvs;
    std::vector<Vec3F> normals;
    std::vector<i32>   indices;

    Mesh(const MeshCreateInfo& createInfo, Error& error) {
        MeshV1Header_T header{};
    
        if (createInfo.view.size() < sizeof(header)) {
            error = Error("Corrupted File!");
            return;
        }

        std::memcpy(&header, createInfo.view.data(), sizeof(header));

        u64 offset = sizeof(MeshV1Header_T);
       
        if (header.magic != 4122545413955139894) {
            error = Error("Invalid File Type!");
            return;
        }

        if (header.version <= 0 || header.version > CURRENT_MESH_BIN_VERSION) {
            error = Error("Invalid Mesh File Version!");
            return;
        }

        if (header.version == 1) {
            vertices.resize(header.vertexCount);
            uvs.resize(header.indexCount);
            normals.resize(header.indexCount);
            indices.resize(header.indexCount);
        
            std::memcpy(vertices.data(), createInfo.view.data() + offset, sizeof(Vec3F) * header.vertexCount);
            offset += sizeof(Vec3F) * header.vertexCount;
            std::memcpy(uvs.data(), createInfo.view.data() + offset, sizeof(Vec2F) * header.vertexCount);
            offset += sizeof(Vec2F) * header.vertexCount;
            std::memcpy(normals.data(), createInfo.view.data() + offset, sizeof(Vec3F) * header.vertexCount);
            offset += sizeof(Vec3F) * header.vertexCount;
            std::memcpy(indices.data(), createInfo.view.data() + offset, sizeof(i32) * header.indexCount);
        }
        
        error = Error();
    }
};
