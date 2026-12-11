#include "engine/component/collider/box_collider.h"

BoxCollider::BoxCollider(Entity& entity, const dvl::Vec3& center, const dvl::Vec3& size)
    : Collider(entity), box{center, size}
{    
}
