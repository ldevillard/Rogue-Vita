#pragma once

#include "dvl/geometry/geometry.h"

// TODO: Create a collision result struct
namespace dvl
{
    bool Intersects(const Sphere& sphere, const Obb& box);
    bool Intersects(const Ray& ray, const Obb& box, float& outDistance, Vec3& outNormal);
    bool Intersects(const Circle &circleA, const Circle &circleB, float& outPenetration, Vec2& outNormal);
    bool Intersects(const Circle& circle, const Obb2D& box, float& outPenetration, Vec2& outNormal);
}
