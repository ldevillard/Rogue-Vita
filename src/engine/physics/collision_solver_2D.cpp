#include "engine/physics/collision_solver_2D.h"

#include <dvl/physics/physics.h>

#include "engine/component/collider/box_collider_2D.h"
#include "engine/component/collider/circle_collider.h"
#include "engine/core/entity.h"

void CollisionSolver2D::Solve(Collider2D *colliderA, Collider2D *colliderB)
{
    CircleCollider* circleA = colliderA->As<CircleCollider>();
    CircleCollider* circleB = colliderB->As<CircleCollider>();

    BoxCollider2D* boxA = colliderA->As<BoxCollider2D>();
    BoxCollider2D* boxB = colliderB->As<BoxCollider2D>();

    if (circleA && circleB)
    {
        SolveCircleCircle(circleA, circleB);
    }
    else if (boxA && circleB)
    {
        SolveBoxCircle(boxA, circleB);
    }
    else if (boxB && circleA)
    {
        SolveBoxCircle(boxB, circleA);
    }
}

void CollisionSolver2D::SolveCircleCircle(CircleCollider *circleA, CircleCollider *circleB)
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

void CollisionSolver2D::SolveBoxCircle(BoxCollider2D *boxCollider, CircleCollider *circleCollider)
{
    const Transform& transformBox = boxCollider->GetTransform();
    Transform& transformCircle = circleCollider->GetTransform();

    const dvl::Vec3 worldCenterBox = transformBox.TransformPoint(dvl::Vec3(boxCollider->box2D.center.x, 0.0f, boxCollider->box2D.center.y));
    const dvl::Vec3 worldCenterCircle = transformCircle.TransformPoint(dvl::Vec3(circleCollider->circle.center.x, 0.0f, circleCollider->circle.center.y));

    dvl::Obb2D worldBox =
    {
        dvl::Vec2(worldCenterBox.x, worldCenterBox.z),
        boxCollider->box2D.size * dvl::Abs(dvl::Vec2(transformBox.scale.x, transformBox.scale.z)) * 0.5f,
        transformBox.rotation.ToEuler().y
    };

    dvl::Circle worldCircle = circleCollider->circle;
    worldCircle.center = dvl::Vec2(worldCenterCircle.x, worldCenterCircle.z);

    float outPenetration = 0.0f;
    dvl::Vec2 outNormal = dvl::Vec2(0.0f, 0.0f);

    if (dvl::Intersects(worldCircle, worldBox, outPenetration, outNormal))
    {
        const dvl::Vec2 correction = outNormal * outPenetration;
        
        transformCircle.position += dvl::Vec3(correction.x, 0.0f, correction.y);
    }
}