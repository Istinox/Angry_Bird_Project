#pragma once
#include <cyclone/collide_fine.h>
#include "../EntityId.h"

enum class ColliderType { Sphere, Box };

struct PhysicsRegistration
{
	EntityId id{};
	cyclone::RigidBody* bodyPtr = nullptr;
	cyclone::CollisionPrimitive* collisionPtr = nullptr;
	ColliderType type = ColliderType::Sphere;
};