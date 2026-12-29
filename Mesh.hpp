#pragma once
#include <Math.hpp>
#include <IO.hpp>
#include <vector>

struct MeshV1Header_T {
    i64 magic;
    i64 version;
    i64 vertexCount;
    i64 indexCount;
};

static_assert(sizeof(MeshV1Header_T) == 32);
static_assert(sizeof(Vec3F) == 12);
static_assert(sizeof(Vec2F) == 8);
static_assert(sizeof(i32) == 4);

struct Mesh {
    std::vector<Vec3F> vertices;
    std::vector<Vec2F> uvs;
    std::vector<Vec3F> normals;
    std::vector<i32> indices;

    Mesh(IO::File& file) {
        MeshV1Header_T header = (file.Read<MeshV1Header_T>(0))[0];
        
        u64 offset = sizeof(MeshV1Header_T);
        
        vertices = file.Read<Vec3F>(offset, header.vertexCount);
        offset += sizeof(Vec3F) * header.vertexCount;
        
        uvs = file.Read<Vec2F>(offset, header.vertexCount);
        offset += sizeof(Vec2F) * header.vertexCount;
        
        normals = file.Read<Vec3F>(offset, header.vertexCount);
        offset += sizeof(Vec3F) * header.vertexCount;
        
        indices = file.Read<i32>(offset, header.indexCount);
        offset += sizeof(i32) * header.indexCount;
    }
};
