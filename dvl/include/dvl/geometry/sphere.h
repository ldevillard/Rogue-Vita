#pragma once

#include "dvl/math/vec.h"

namespace dvl
{
    struct Sphere
    {
        Vec3 center;
        float radius;
    };

    struct Circle
    {
        Vec2 center;
        float radius;
    };
}