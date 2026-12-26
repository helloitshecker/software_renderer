#include "Image.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "external/stb_image.h"
#include <filesystem>

Image::Image(const std::string& path) {
    if (!std::filesystem::exists(path)) return;

    stbi_set_flip_vertically_on_load(1);

    uc8* pixels = stbi_load(path.c_str(), &imageData.w, &imageData.h, &imageData.c, 4);
    imageData.pixels = reinterpret_cast<Color*>(pixels);
    if (imageData.pixels == NULL) return;
}

Image::~Image() {
    if (imageData.pixels)
        stbi_image_free(imageData.pixels);
}

const ImageData* Image::Get() const {
    return &imageData;
}
