#include "game/component/player_controller.h"

#include <cmath>

#include <dvl/input/input.h>
#include <dvl/math/math.h>
#include <dvl/tween/tweener.h>

#include "engine/component/camera.h"
#include "engine/component/collider/collider.h"
#include "engine/core/entity.h"
#include "engine/debug/debug_draw.h"
#include "engine/physics/physics.h"
#include "engine/physics/raycast_hit.h"

#include "game/component/enemy.h"
#include "game/component/projectile.h"

PlayerController::PlayerController(Entity& entity)
    : Behavior(entity)
{
}

PlayerController::PlayerController(Entity& entity, EntityRef camera, ComponentRef<Animator> animator, ComponentRef<BoxCollider> collider, const CharacterAnimations& animations, EntityRef bulletPrefab)
    : Behavior(entity), _camera(camera), _animator(animator), _collider(collider), _bulletPrefab(bulletPrefab), _animations(animations)
{
}

PlayerController::~PlayerController()
{
    if (_dashTween != nullptr)
        _dashTween->Kill();
}

void PlayerController::Start()
{
    _animator.Get(GetWorld())->Play(_animations.idle);
}

void PlayerController::Update(float deltaTime)
{
    drawDebugFov();

    if (_dashTween != nullptr)
        return;

    Entity* camera = _camera.Get(GetWorld());
    Animator* animator = _animator.Get(GetWorld());

    if (camera == nullptr || animator == nullptr)
        return;

    const dvl::StickState& stick = dvl::Input::GetState().leftStick;

    dvl::Vec2 input{stick.x, stick.y};
    // Avoid moving faster diagonally
    input = input / std::max(1.0f, input.Length());

    // Projection on XZ plane
    dvl::Vec3 forward = camera->transform.GetForward();
    forward = dvl::Vec3(forward.x, 0.0f, forward.z).Normalized();

    // Projection on XZ plane
    dvl::Vec3 right = camera->transform.GetRight();
    right = dvl::Vec3(right.x, 0.0f, right.z).Normalized();

    const dvl::Vec3 movement = right * input.x + forward * input.y;

    if (!_isAttacking && dvl::Input::IsButtonDown(dvl::GamepadButton::Square))
    {
        attack();

        animator->Play(_animations.attack, animationTransitionDuration);
        _isAttacking = true;
    }

    if (_isAttacking)
    {
        if (!animator->IsFinished())
        {
            entity.transform.rotation = dvl::Nlerp(entity.transform.rotation, _aimRotation, rotationSpeed * deltaTime);
            return;
        }

        _isAttacking = false;
    }

    if (movement.LengthSquared() == 0.0f)
    {
        animator->Play(_animations.idle, animationTransitionDuration);
        return;
    }

    animator->Play(_animations.run, animationTransitionDuration);

    if (dvl::Input::IsButtonDown(dvl::GamepadButton::Circle))
    {
        dash();
        return;
    }
    
    entity.transform.rotation = dvl::Nlerp(entity.transform.rotation, dvl::Quat::LookRotation(movement), rotationSpeed * deltaTime);
    entity.transform.position += movement * moveSpeed * deltaTime;
}

void PlayerController::dash()
{
    const dvl::Vec3 from = entity.transform.position;
    const dvl::Vec3 direction = entity.transform.GetForward();

    dvl::Vec3 to = from + direction * dashDistance;
    float duration = dashDuration;

    BoxCollider* collider = _collider.Get(GetWorld());

    // Test and resolve if the dash will go through a wall
    RaycastHit hit;
    if (collider != nullptr && Physics::Raycast(from, direction, hit, dashDistance, collider))
    {
        // Dash distance resolve
        const float halfExtent = collider->box.size.x * 0.5f;
        to = hit.point - direction * halfExtent;

        // Dash duration resolve
        const float distance = (to - from).Length();
        const float ratio = dashDistance > 0.0f ? dvl::Clamp(distance / dashDistance, 0.0f, 1.0f) : 0.0f;

        duration *= ratio;
    }

    dvl::Tween<dvl::Vec3>& tween = dvl::Tweener::Create(from, to, duration, dvl::Easing::OutSine);
    _dashTween = &tween;

    tween.OnUpdate([this](const dvl::Vec3& position)
    {
        entity.transform.position = position;
    });

    tween.OnComplete([this]()
    {
        _dashTween = nullptr;
    });
}

void PlayerController::attack()
{
    _aimRotation = entity.transform.rotation;
    
    std::vector<Collider*> colliders = Physics::OverlapSphere(entity.transform.position, detectionRadius);
    
    const Transform* target = nullptr;
    float bestScore = -dvl::Infinity;

    for (Collider* collider : colliders)
    {
        if (collider->GetEntity() == &entity || collider->GetEntity()->GetComponent<Enemy>() == nullptr)
        {
            continue;
        }

        const Transform& colliderTransform = collider->GetTransform();
        
        if ((colliderTransform.position - entity.transform.position).LengthSquared() > 1)
        {
            dvl::Vec3 direction = (colliderTransform.position - entity.transform.position).Normalized();
            float score = dvl::Dot(entity.transform.GetForward(), direction);

            // Field of view condition
            if (score > std::cos(dvl::Radians(50.0f)) && score > bestScore)
            {
                target = &colliderTransform;
                bestScore = score;
            }
        }

        DebugDraw::DrawWireCube(collider->GetTransform().position, dvl::Vec3::One(), dvl::Vec4(1.0f, 0.0f, 0.0f, 1.0f));
    }

    if (target != nullptr)
    {
        dvl::Vec3 direction = (target->position - entity.transform.position).Normalized();
        direction.y = 0.0f;
        _aimRotation = dvl::Quat::LookRotation(direction);
    }

    World& world = GetWorld();
    Entity* cube = world.Instantiate(*_bulletPrefab.Get(world));
    cube->transform.rotation = _aimRotation;
    cube->transform.position = entity.transform.position + cube->transform.GetForward() * 0.4f;
    
    Projectile* projectile = cube->GetComponent<Projectile>();
    projectile->Launch();
}

void PlayerController::drawDebugFov()
{
    const float halfAngle = dvl::Radians(50.0f);

    const dvl::Vec3 origin = entity.transform.position;
    const dvl::Vec3 forward = entity.transform.GetForward();
    const dvl::Vec3 right = entity.transform.GetRight();

    const dvl::Vec3 rightLimit = forward * std::cos(halfAngle) + right * std::sin(halfAngle);

    const dvl::Vec3 leftLimit = forward * std::cos(halfAngle) - right * std::sin(halfAngle);

    const dvl::Vec4 blue(0.0f, 0.0f, 1.0f, 1.0f);
    const dvl::Vec4 magenta(1.0f, 0.0f, 1.0f, 1.0f);

    DebugDraw::DrawLine(origin, origin + forward * detectionRadius, blue);
    DebugDraw::DrawLine(origin, origin + rightLimit * detectionRadius, magenta);
    DebugDraw::DrawLine(origin, origin + leftLimit * detectionRadius, magenta);

    DebugDraw::DrawCircle(entity.transform.position, detectionRadius, dvl::Vec4(0.0f, 1.0f, 1.0f, 1.0f));
}
