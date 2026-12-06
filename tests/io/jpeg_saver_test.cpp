#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <type_traits>

// stb_image reads the saved files back. Its implementation is compiled here, once.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "colour/colour.hpp"
#include "image/image.hpp"
#include "io/image_saver.hpp"
#include "io/jpeg_saver.hpp"

namespace {

// A path in the system temp directory, removed when the object goes out of scope.
class TempFile {
private:
    std::filesystem::path _path;

public:
    explicit TempFile(const std::string& name)
        : _path(std::filesystem::temp_directory_path() / name) {
        std::filesystem::remove(_path);
    }
    ~TempFile() { std::filesystem::remove(_path); }

    std::string string() const { return _path.string(); }
};

// Pixels of a JPEG file, read back as 8-bit RGB with stb_image.
struct DecodedJpeg {
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* rgb = nullptr;

    explicit DecodedJpeg(const std::string& path) { rgb = stbi_load(path.c_str(), &width, &height, &channels, 3); }
    ~DecodedJpeg() { stbi_image_free(rgb); }
    DecodedJpeg(const DecodedJpeg&) = delete;
    DecodedJpeg& operator=(const DecodedJpeg&) = delete;
};

}  // namespace

// ---------- structure ----------

TEST_CASE("JpegSaver is a concrete ImageSaver", "[saver][jpeg]") {
    STATIC_REQUIRE(std::is_base_of_v<ImageSaver, JpegSaver>);
    STATIC_REQUIRE_FALSE(std::is_abstract_v<JpegSaver>);
}

// ---------- saving ----------

TEST_CASE("Saving writes a JPEG file that can be read back, with the image's dimensions", "[saver][jpeg]") {
    TempFile file("raytracer_jpeg_saver_dimensions.jpg");
    Image image(5u, 4u);

    JpegSaver().save(image, file.string());

    DecodedJpeg jpeg(file.string());
    REQUIRE(jpeg.rgb != nullptr);
    REQUIRE(jpeg.width == 5);
    REQUIRE(jpeg.height == 4);
    REQUIRE(jpeg.channels == 3);
}

TEST_CASE("Saving keeps the colours, within JPEG's small losses", "[saver][jpeg]") {
    TempFile file("raytracer_jpeg_saver_colours.jpg");
    // One colour everywhere: (1, 0.5, 0) is (255, 128, 0) once converted to bytes.
    Image image(8u, 8u);
    for (unsigned int y = 0; y < 8u; ++y) {
        for (unsigned int x = 0; x < 8u; ++x) {
            image.setPixel(x, y, Colour(1.0, 0.5, 0.0));
        }
    }

    JpegSaver().save(image, file.string());

    // JPEG is lossy, so each component may move a little.
    DecodedJpeg jpeg(file.string());
    REQUIRE(jpeg.rgb != nullptr);
    REQUIRE(std::abs(jpeg.rgb[0] - 255) <= 5);
    REQUIRE(std::abs(jpeg.rgb[1] - 128) <= 5);
    REQUIRE(std::abs(jpeg.rgb[2] - 0) <= 5);
}

TEST_CASE("Saving a JPEG to a path that cannot be written throws", "[saver][jpeg]") {
    Image image(1u, 1u);

    REQUIRE_THROWS_AS(JpegSaver().save(image, "/nonexistent-directory/out.jpg"), std::runtime_error);
}
