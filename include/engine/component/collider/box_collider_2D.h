#pragma once

#include <dvl/geometry/geometry.h>

#include "engine/component/collider/collider.h"

class BoxCollider2D : public Collider
{
public:
    BoxCollider2D(Entity& entity, const dvl::Vec2& center = dvl::Vec2::Zero(), const dvl::Vec2& size = dvl::Vec2::One());
    
    COMPONENT_TYPES(BoxCollider2D, Collider, Component)
    COMPONENT_FIELDS(Collider, box2D)

    dvl::Box2D box2D = 
    {
        dvl::Vec2::Zero(), 
        dvl::Vec2::One()
    };
};