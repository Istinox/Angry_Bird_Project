#pragma once
#include "GameEntity.h"
#include <cyclone/collide_fine.h>

class Projectile : public GameEntity
{
private:
	cyclone::CollisionSphere collisionSphere;
public:
	Projectile(EntityId id) : GameEntity(id) { collisionSphere.body = &getBody(); };
	void fire(); // ShotSettings.
	void draw() override;
	void registerPhysics(PhysicsWorld& world) override;
	virtual void configurePhysics(PhysicsWorld& physicsWorld) {};

	cyclone::CollisionSphere getCollisionSphere() const { return collisionSphere; }
};