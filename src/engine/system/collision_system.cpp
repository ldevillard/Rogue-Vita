#include "engine/system/collision_system.h"

#include "engine/component/collider/collider_2D.h"
#include "engine/physics/collision_solver_2D.h"

void CollisionSystem::Update(std::vector<Collider2D*> colliders) const
{
    CollisionSolver2D solver2D = {};

    for (size_t i = 0; i < colliders.size(); i++)
    {
        for (size_t j = i + 1; j < colliders.size(); j++)
        {
            solver2D.Solve(colliders[i], colliders[j]);
        }
    }
}
