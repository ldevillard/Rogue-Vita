#include "engine/physics/collision_solver_2D.h"

#include <dvl/physics/physics.h>

#include "engine/component/collider/circle_collider.h"
#include "engine/core/entity.h"

void CollisionSolver2D::Solve(Collider2D *colliderA, Collider2D *colliderB)
{
    CircleCollider* circleA = colliderA->As<CircleCollider>();
    CircleCollider* circleB = colliderB->As<CircleCollider>();

    if (circleA && circleB)
    {
        const dvl::Vec3 worldCenterA = circleA->GetTransform().TransformPoint(dvl::Vec3(circleA->circle.center.x, 0.0f, circleA->circle.center.y));
        const dvl::Vec3 worldCenterB = circleB->GetTransform().TransformPoint(dvl::Vec3(circleB->circle.center.x, 0.0f, circleB->circle.center.y));
        
        dvl::Circle worldCircleA = circleA->circle;
        dvl::Circle worldCircleB = circleB->circle;
        
        worldCircleA.center = dvl::Vec2(worldCenterA.x, worldCenterA.z);
        worldCircleB.center = dvl::Vec2(worldCenterB.x, worldCenterB.z);

        float outPenetration = 0.0f;
        dvl::Vec2 outNormal = dvl::Vec2(0.0f, 0.0f);

        if (dvl::Intersects(worldCircleA, worldCircleB, outPenetration, outNormal))
        {
            Transform& transformA = circleA->GetTransform();
            Transform& transformB = circleB->GetTransform();

            const dvl::Vec2 correction = outNormal * (outPenetration * 0.5f);
            
            transformA.position = transformA.position - dvl::Vec3(correction.x, 0.0f, correction.y);
            transformB.position = transformB.position + dvl::Vec3(correction.x, 0.0f, correction.y);
        }
    }
}
