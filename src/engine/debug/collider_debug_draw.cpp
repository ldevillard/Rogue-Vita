#include "engine/debug/collider_debug_draw.h"

#include <dvl/log/log.h>

#include "engine/render/renderer.h"
#include "engine/component/collider/collider.h"
#include "engine/component/collider/box_collider.h"
#include "engine/component/collider/box_collider_2D.h"
#include "engine/component/collider/circle_collider.h"
#include "engine/core/transform.h"
#include "engine/debug/debug_draw.h"

void ColliderDebugDraw::Draw(const std::vector<Collider*> colliders)
{
    for (Collider* collider : colliders)
    {
        if (BoxCollider* boxCollider = collider->As<BoxCollider>())
        {
            const Transform& transform = boxCollider->GetTransform();
            DebugDraw::DrawWireCube(boxCollider->box.center, boxCollider->box.size, dvl::Vec4(0.0f, 1.0f, 0.0f, 1.0f), transform.GetMatrix());
        }
        else if (BoxCollider2D* boxCollider2D = collider->As<BoxCollider2D>())
        {
            Transform transform = boxCollider2D->GetTransform();
            transform.position.y = 0.5f;

            dvl::Vec3 center = {boxCollider2D->box2D.center.x, 0.0f, boxCollider2D->box2D.center.y};
            dvl::Vec3 size = {boxCollider2D->box2D.size.x, 0.0f, boxCollider2D->box2D.size.y};

            DebugDraw::DrawSquare(center, size, dvl::Vec4(1.0f, 1.0f, 0.0f, 1.0f), transform.GetMatrix());
        }
        else if (CircleCollider* circleCollider = collider->As<CircleCollider>())
        {
            Transform transform = circleCollider->GetTransform();
            transform.position.y = 0.5f;

            DebugDraw::DrawCircle(dvl::Vec3::Zero(), circleCollider->circle.radius, dvl::Vec4(1.0f, 1.0f, 0.0f, 1.0f), transform.GetMatrix());
        }
        else
        {
            dvl::Log(dvl::LogLevel::Error, "Collider type not handled!");
        }
    }
}