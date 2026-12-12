#include "unit_test.h"

#include "engine/component/collider/box_collider.h"
#include "engine/core/entity.h"
#include "engine/core/world.h"
#include "engine/physics/physics.h"
#include "engine/physics/raycast_hit.h"

namespace
{
    constexpr float Epsilon = 0.0001f;
}

DVL_TEST(PhysicsRaycastCanIgnoreACollider)
{
    World world;
    Entity* firstEntity = world.CreateEntity();
    Entity* secondEntity = world.CreateEntity();
    firstEntity->transform.position = dvl::Vec3(0.0f, 0.0f, 0.0f);
    secondEntity->transform.position = dvl::Vec3(3.0f, 0.0f, 0.0f);
    BoxCollider& firstCollider = firstEntity->AddComponent<BoxCollider>();
    BoxCollider& secondCollider = secondEntity->AddComponent<BoxCollider>();
    Physics::Initialize(&world);

    RaycastHit firstHit;
    const bool hitFirstCollider = Physics::Raycast(dvl::Vec3(-2.0f, 0.0f, 0.0f), dvl::Vec3(1.0f, 0.0f, 0.0f), firstHit);

    RaycastHit secondHit;
    const bool hitSecondCollider = Physics::Raycast(dvl::Vec3(-2.0f, 0.0f, 0.0f), dvl::Vec3(1.0f, 0.0f, 0.0f), secondHit, dvl::Infinity, &firstCollider);

    Physics::Initialize(nullptr);

    DVL_EXPECT_TRUE(hitFirstCollider);
    DVL_EXPECT_TRUE(firstHit.collider == &firstCollider);
    DVL_EXPECT_NEAR(firstHit.distance, 1.5f, Epsilon);
    DVL_EXPECT_TRUE(hitSecondCollider);
    DVL_EXPECT_TRUE(secondHit.collider == &secondCollider);
    DVL_EXPECT_NEAR(secondHit.distance, 4.5f, Epsilon);

    return true;
}

DVL_TEST(PhysicsRaycastReturnsTheClosestCollider)
{
    World world;
    Entity* farEntity = world.CreateEntity();
    Entity* nearEntity = world.CreateEntity();
    farEntity->transform.position = dvl::Vec3(3.0f, 0.0f, 0.0f);
    nearEntity->transform.position = dvl::Vec3(0.0f, 0.0f, 0.0f);
    farEntity->AddComponent<BoxCollider>();
    BoxCollider& nearCollider = nearEntity->AddComponent<BoxCollider>();
    Physics::Initialize(&world);

    RaycastHit hit;
    const bool didHit = Physics::Raycast(dvl::Vec3(-2.0f, 0.0f, 0.0f), dvl::Vec3(2.0f, 0.0f, 0.0f), hit);

    Physics::Initialize(nullptr);

    DVL_EXPECT_TRUE(didHit);
    DVL_EXPECT_TRUE(hit.collider == &nearCollider);
    DVL_EXPECT_NEAR(hit.distance, 1.5f, Epsilon);
    DVL_EXPECT_NEAR(hit.point.x, -0.5f, Epsilon);

    return true;
}

DVL_TEST(PhysicsRaycastRespectsMaxDistanceAndClearsMissedHit)
{
    World world;
    Entity* entity = world.CreateEntity();
    entity->AddComponent<BoxCollider>();
    Physics::Initialize(&world);

    RaycastHit hit;
    const bool hitWithinRange = Physics::Raycast(dvl::Vec3(-2.0f, 0.0f, 0.0f), dvl::Vec3(1.0f, 0.0f, 0.0f), hit, 2.0f);
    Collider* colliderHitWithinRange = hit.collider;
    const float hitDistanceWithinRange = hit.distance;
    const bool hitOutsideRange = Physics::Raycast(dvl::Vec3(-2.0f, 0.0f, 0.0f), dvl::Vec3(1.0f, 0.0f, 0.0f), hit, 1.0f);

    Physics::Initialize(nullptr);

    DVL_EXPECT_TRUE(hitWithinRange);
    DVL_EXPECT_TRUE(colliderHitWithinRange != nullptr);
    DVL_EXPECT_NEAR(hitDistanceWithinRange, 1.5f, Epsilon);
    DVL_EXPECT_TRUE(hit.collider == nullptr);
    DVL_EXPECT_FALSE(hitOutsideRange);
    DVL_EXPECT_TRUE(hit.collider == nullptr);
    DVL_EXPECT_EQ(hit.distance, 0.0f);

    return true;
}

DVL_TEST(PhysicsOverlapSphereReturnsIntersectingColliders)
{
    World world;
    Entity* firstEntity = world.CreateEntity();
    Entity* secondEntity = world.CreateEntity();
    Entity* distantEntity = world.CreateEntity();
    firstEntity->transform.position = dvl::Vec3(0.0f, 0.0f, 0.0f);
    secondEntity->transform.position = dvl::Vec3(1.2f, 0.0f, 0.0f);
    distantEntity->transform.position = dvl::Vec3(4.0f, 0.0f, 0.0f);
    BoxCollider& firstCollider = firstEntity->AddComponent<BoxCollider>();
    BoxCollider& secondCollider = secondEntity->AddComponent<BoxCollider>();
    distantEntity->AddComponent<BoxCollider>();
    Physics::Initialize(&world);

    const std::vector<Collider*> overlaps = Physics::OverlapSphere(dvl::Vec3(0.6f, 0.0f, 0.0f), 0.25f);

    Physics::Initialize(nullptr);

    DVL_EXPECT_EQ(overlaps.size(), static_cast<std::size_t>(2));
    DVL_EXPECT_TRUE(overlaps[0] == &firstCollider);
    DVL_EXPECT_TRUE(overlaps[1] == &secondCollider);

    return true;
}

DVL_TEST(PhysicsOverlapSphereReturnsNoCollidersWhenThereIsNoIntersection)
{
    World world;
    Entity* entity = world.CreateEntity();
    entity->transform.position = dvl::Vec3(4.0f, 0.0f, 0.0f);
    entity->AddComponent<BoxCollider>();
    Physics::Initialize(&world);

    const std::vector<Collider*> overlaps = Physics::OverlapSphere(dvl::Vec3::Zero(), 0.25f);

    Physics::Initialize(nullptr);

    DVL_EXPECT_TRUE(overlaps.empty());

    return true;
}
