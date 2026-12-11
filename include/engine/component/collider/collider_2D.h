#pragma once

#include "engine/component/collider/collider.h"

// It is assumed that a collider should live in an entity that has no parent, so the collider lives in world space
class Collider2D : public Collider
{
public:
    Collider2D(Entity& entity);
    
    COMPONENT_TYPES(Collider2D, Collider, Component)
    COMPONENT_FIELDS(Component, )
};