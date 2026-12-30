#pragma once
#include <Core/Types.hpp>
#include <Core/Error.hpp>

struct ImageCreateInfo {
    BinaryView view;
};

struct Image {
    i32 w;
    i32 h;
    i32 c;
    std::span<Color> pixels;

    Image(const ImageCreateInfo& createInfo, Error& error);
    ~Image();

};
