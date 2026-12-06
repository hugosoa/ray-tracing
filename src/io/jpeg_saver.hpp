#pragma once

#include <string>

#include "io/image_saver.hpp"

// Saves an image to disk as an 8-bit RGB JPEG file, using stb_image_write (ADR 0008).
class JpegSaver : public ImageSaver {
public:
    // Encodes the image as JPEG (quality 90) and writes it to path, replacing any existing file.
    // Colour components are clamped to [0, 1], then scaled to [0, 255].
    // JPEG is lossy: the saved colours are close to, not exactly, the image's.
    // Throws std::runtime_error if the file cannot be written.
    void save(const Image& image, const std::string& path) override;
};
