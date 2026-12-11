#include "engine/component/collider/box_collider_2D.h"

BoxCollider2D::BoxCollider2D(Entity& entity, const dvl::Vec2& center, const dvl::Vec2& size)
    : Collider2D(entity), box2D{center, size}
{    
}
