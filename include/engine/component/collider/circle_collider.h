#pragma once

#include <dvl/geometry/geometry.h>

#include "engine/component/collider/collider_2D.h"

class CircleCollider : public Collider2D
{
public:
    CircleCollider(Entity& entity, float radius = 0.5f);
    
    COMPONENT_TYPES(CircleCollider, Collider2D, Collider, Component)
    COMPONENT_FIELDS(Collider, circle)

    dvl::Circle circle = 
    {
        0.5f
    };
};