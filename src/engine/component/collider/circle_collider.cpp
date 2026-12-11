#include "engine/component/collider/circle_collider.h"

CircleCollider::CircleCollider(Entity& entity, dvl::Vec2 center, float radius)
    : Collider2D(entity), circle{center, radius}
{    
}
