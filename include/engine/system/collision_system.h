#pragma once

#include <vector>

class Collider2D;

class CollisionSystem
{
public:
    void Update(std::vector<Collider2D*> colliders) const;
};
