#pragma once
#include "Physics/PhysicsWorld.h"

class GameEntity
{
public:
	GameEntity(EntityId id) : id(id) {}
	virtual ~GameEntity() = default;
	virtual void draw() = 0;
	virtual void registerPhysics(PhysicsWorld& world) = 0;

	EntityId getId() const { return id; }
	cyclone::RigidBody& getBody() { return body; }

private:
	EntityId id;
	cyclone::RigidBody body;
};

