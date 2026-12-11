#pragma once

class Collider2D;

class CollisionSolver2D
{
public:
    void Solve(Collider2D *colliderA, Collider2D *colliderB);
};