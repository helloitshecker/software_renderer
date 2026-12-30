#include "Image.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include <External/stb_image.h>

Image::Image(const ImageCreateInfo& createInfo, Error& error) {
    stbi_set_flip_vertically_on_load(1);

    uc8* raw = stbi_load_from_memory(createInfo.view.data(), createInfo.view.size(), &w, &h, &c, 4);
    if (!raw) {
        error = Error("Failed to decode image!");
        return;
    }

    Color* raw_color = reinterpret_cast<Color*>(raw);
    pixels = {raw_color, static_cast<u64>(w) * h}; 
}

Image::~Image() {
    if (!pixels.empty()) stbi_image_free(pixels.data());
}
