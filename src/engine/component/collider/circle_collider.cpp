#include "engine/component/collider/circle_collider.h"

#include "engine/component/collider/collider.h"

CircleCollider::CircleCollider(Entity& entity, float radius)
    : Collider(entity), circle{radius}
{    
}
