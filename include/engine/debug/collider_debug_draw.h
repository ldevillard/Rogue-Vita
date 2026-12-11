#pragma once

#include <vector>

class Collider;
class Renderer;

class ColliderDebugDraw
{
public:
    static void Draw(const std::vector<Collider*> colliders);
};