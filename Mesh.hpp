#pragma once
#include <Math.hpp>
#include <vector>

class Mesh {
    std::vector<Vec3F> vertices;
    std::vector<Vec2F> uvs;
    std::vector<Vec3F> normals;

    std::vector<i32> vertexIndices;
    std::vector<i32> uvIndices;
    std::vector<i32> normalIndices;


};
