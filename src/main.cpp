#include <iostream>
#include <memory>
#include "math/vector.hpp"
#include "geometry/sphere.hpp"
#include "geometry/plane.hpp"
#include "geometry/triangle.hpp"
#include "scene/scene.hpp"
#include "colour/colour.hpp"
#include "material/lambert_shader.hpp"
#include "light/light.hpp"
#include "camera/camera.hpp"
#include "image/image.hpp"
#include "io/jpeg_saver.hpp"

int main() {
    std::cout << "Hello, Raytracer!\n";

    const int imageWidth = 512;
    const int imageHeight = 512;

    Camera camera(Vector(0, 0, -1), 2.0);

    // White light up, left and in front of the sphere.
    Light light(Vector(-10, 10, -5), Colour(1, 1, 1));
    Scene scene(light);

    // Yellow sphere: centre, radius and material.
    auto yellow = std::make_shared<LambertShader>(Colour(1, 1, 0));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, yellow));

    // Grey floor, just under the sphere.
    auto grey = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), grey));

    // Blue triangle standing on the floor, right of the sphere, facing the camera:
    // its normal (B - A) x (C - A) is (0, 0, -1).
    auto blue = std::make_shared<LambertShader>(Colour(0.2, 0.5, 1));
    scene.add(std::make_unique<Triangle>(Vector(6, -5, 10), Vector(8, 1, 10), Vector(10, -5, 10), blue));

    Image image = camera.render(scene, imageWidth, imageHeight);

    JpegSaver saver = JpegSaver();
    saver.save(image, "image.jpg");

    return 0;
}
