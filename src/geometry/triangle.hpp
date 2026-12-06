#pragma once

#include <memory>
#include <optional>

#include "math/vector.hpp"
#include "ray/ray.hpp"
#include "material/material.hpp"
#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "geometry/plane.hpp"

// A flat triangle, defined by its three corners A, B and C.
// It lies in a plane, so it finds the hit with that plane first,
// then keeps it only if the point is inside its three edges.
class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;

    // The plane the triangle lies in, with the triangle's material.
    Plane _plane;

public:
    // Creates the triangle with corners `a`, `b` and `c`, shaded by `material`.
    // Its normal is (b - a) x (c - a), normalised: list the corners so that it
    // points to the side that should be lit.
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material);

    // The hit with the triangle's plane, if it is inside the triangle; std::nullopt otherwise.
    std::optional<HitInfo> hit(const Ray& ray) const override;
};
