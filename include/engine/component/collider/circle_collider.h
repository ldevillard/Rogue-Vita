#pragma once

#include <dvl/geometry/geometry.h>

#include "engine/component/collider/collider.h"

class CircleCollider : public Collider
{
public:
    CircleCollider(Entity& entity, float radius = 0.5f);
    
    COMPONENT_TYPES(CircleCollider, Collider, Component)
    COMPONENT_FIELDS(Collider, circle)

    dvl::Circle circle = 
    {
        0.5f
    };
};