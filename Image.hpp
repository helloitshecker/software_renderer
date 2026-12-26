#pragma once
#include <Types.hpp>
#include <string>

struct ImageData {
    // width of image
    int w{};
    // height of image
    int h{};
    // channels
    int c{};

    Color* pixels;
};

class Image {
   ImageData imageData{}; 

public:
    Image(const std::string& path);
    ~Image();

    const ImageData* Get() const;
};
