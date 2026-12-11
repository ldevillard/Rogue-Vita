#include "engine/component/collider/circle_collider.h"

CircleCollider::CircleCollider(Entity& entity, float radius)
    : Collider2D(entity), circle{radius}
{    
}
