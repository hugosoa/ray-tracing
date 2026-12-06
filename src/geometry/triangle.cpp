#include "geometry/triangle.hpp"

#include <utility>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _plane(a, (b - a).cross(c - a), std::move(material)) {}

std::optional<HitInfo> Triangle::hit(const Ray& ray) const {
    // Where the ray meets the triangle's plane (parallel or behind: no hit).
    std::optional<HitInfo> hit = _plane.hit(ray);
    if (!hit) {
        return std::nullopt;
    }

    // The point is inside if it is on the inner side of each edge A->B, B->C, C->A:
    // the cross product of the edge and the point then points the same way as the normal.
    const Vector& p = hit->point;
    const Vector& n = hit->normal;
    if ((_b - _a).cross(p - _a).dot(n) < 0.0) { return std::nullopt; }
    if ((_c - _b).cross(p - _b).dot(n) < 0.0) { return std::nullopt; }
    if ((_a - _c).cross(p - _c).dot(n) < 0.0) { return std::nullopt; }

    return hit;
}
