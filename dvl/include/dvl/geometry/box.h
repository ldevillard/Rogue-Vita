#pragma once

#include "dvl/math/math.h"

namespace dvl
{
    struct Box
    {
        Vec3 center;
        Vec3 size;
    };

    struct Obb
    {
        Vec3 center;
        Vec3 halfExtents;
        Quat rotation;
    };

    struct Box2D
    {
        Vec2 center;
        Vec2 size;
    };

    struct Obb2D
    {
        Vec2 center;
        Vec2 halfExtents;
        float rotation;
    };
}