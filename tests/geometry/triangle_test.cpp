#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <optional>

#include "geometry/triangle.hpp"
#include "geometry/shape.hpp"
#include "geometry/hit_info.hpp"
#include "math/vector.hpp"
#include "ray/ray.hpp"
#include "colour/colour.hpp"
#include "material/flat_shader.hpp"

// In every test, the triangle stands in the plane z = 5, facing the origin:
// A = (-1, -1, 5), B = (0, 1, 5), C = (1, -1, 5).
// Its normal is (B - A) x (C - A) = (1, 2, 0) x (2, 0, 0) = (0, 0, -4), so (0, 0, -1) once normalised.

TEST_CASE("A ray through the middle of the triangle hits it", "[triangle][hit]") {
    auto material = std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0));
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0), material);
    // n.(A - O) = -5 and n.D = -1, so t = 5 and the hit is at (0, 0, 5), inside the triangle.
    Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));

    std::optional<HitInfo> hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == 5.0);
    REQUIRE(hit->point.getX() == 0.0);
    REQUIRE(hit->point.getY() == 0.0);
    REQUIRE(hit->point.getZ() == 5.0);
    REQUIRE(hit->normal.getX() == 0.0);
    REQUIRE(hit->normal.getY() == 0.0);
    REQUIRE(hit->normal.getZ() == -1.0);
    REQUIRE(hit->material == material.get());
}

TEST_CASE("A triangle behind the ray is not hit", "[triangle][hit]") {
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0),
                      std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0)));
    // The ray starts at z = 10 and goes towards +z: the triangle's plane is met at t = -5.
    Ray ray(Vector(0.0, 0.0, 10.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

// The three rays below hit the triangle's plane, but outside the triangle: one past each edge.

TEST_CASE("A ray passing right of the edge from B to C misses the triangle", "[triangle][hit]") {
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0),
                      std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0)));
    // Meets the plane at (2, 0, 5).
    Ray ray(Vector(2.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A ray passing below the edge from C to A misses the triangle", "[triangle][hit]") {
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0),
                      std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0)));
    // Meets the plane at (0, -2, 5).
    Ray ray(Vector(0.0, -2.0, 0.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A ray passing left of the edge from A to B misses the triangle", "[triangle][hit]") {
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0),
                      std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0)));
    // Meets the plane at (-1, 1, 5).
    Ray ray(Vector(-1.0, 1.0, 0.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("A triangle can be hit through a Shape reference", "[triangle][shape]") {
    Triangle triangle(Vector(-1.0, -1.0, 5.0), Vector(0.0, 1.0, 5.0), Vector(1.0, -1.0, 5.0),
                      std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0)));
    const Shape& shape = triangle;
    Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));

    REQUIRE(shape.hit(ray).has_value());
}
