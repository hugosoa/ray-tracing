#include "io/jpeg_saver.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// stb_image_write's implementation is compiled here, once.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

namespace {

// From 0 (worst) to 100 (best): 90 keeps the image sharp and the file small.
const int quality = 90;

// Converts a colour component from [0, 1] to a byte in [0, 255].
// Values outside [0, 1] are clamped first. Same conversion as PngSaver.
unsigned char toByte(double component) {
    double clamped = std::clamp(component, 0.0, 1.0);
    return static_cast<unsigned char>(std::lround(clamped * 255.0));
}

}  // namespace

void JpegSaver::save(const Image& image, const std::string& path) {
    // stb_image_write expects the pixels row by row from the top-left corner, 3 bytes (R, G, B) each,
    // which is the same order as Image.
    std::vector<unsigned char> rgb;
    rgb.reserve(static_cast<std::size_t>(image.getWidth()) * image.getHeight() * 3);

    for (unsigned int y = 0; y < image.getHeight(); ++y) {
        for (unsigned int x = 0; x < image.getWidth(); ++x) {
            const Colour& colour = image.getPixel(x, y);
            rgb.push_back(toByte(colour.getR()));
            rgb.push_back(toByte(colour.getG()));
            rgb.push_back(toByte(colour.getB()));
        }
    }

    int written = stbi_write_jpg(path.c_str(), static_cast<int>(image.getWidth()),
                                 static_cast<int>(image.getHeight()), 3, rgb.data(), quality);
    if (written == 0) {
        throw std::runtime_error("cannot save JPEG to '" + path + "'");
    }
}
