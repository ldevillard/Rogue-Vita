#pragma once

class BoxCollider2D;
class CircleCollider;
class Collider2D;

class CollisionSolver2D
{
public:
    void Solve(Collider2D *colliderA, Collider2D *colliderB);

private:
    void SolveCircleCircle(CircleCollider *circleA, CircleCollider *circleB);

    // We assume that the box is static and the circle is dynamic, so we only move the circle
    // Will be done later when static colliders are implemented
    void SolveBoxCircle(BoxCollider2D *boxCollider, CircleCollider *circleCollider);
};