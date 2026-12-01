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

class StandardProjectile : Projectile {
private:
	cyclone::real mass = 1;
	float radius = 0.28;
public:
	void configurePhysics() {
        cyclone::RigidBody rigidBody = getBody();
        cyclone::CollisionSphere sphere = getCollisionSphere();

        rigidBody.setMass(mass);
        const cyclone::real i = static_cast<cyclone::real>(0.4) * mass * radius * radius;
        cyclone::Matrix3 inertia;
        inertia.setInertiaTensorCoeffs(i, i, i);
        rigidBody.setInertiaTensor(inertia);
        rigidBody.setDamping(0.99f, 0.8f);
        sphere.body = &rigidBody;
        sphere.radius = radius;

        rigidBody.calculateDerivedData();
        sphere.calculateInternals();
    }
};

class HeavyProjectile : Projectile {
private:
	cyclone::real mass = 2;
	float radius = 0.36;
public:
    void configurePhysics() {
        cyclone::RigidBody rigidBody = getBody();
        cyclone::CollisionSphere sphere = getCollisionSphere();

        rigidBody.setMass(mass);
        const cyclone::real i = static_cast<cyclone::real>(0.4) * mass * radius * radius;
        cyclone::Matrix3 inertia;
        inertia.setInertiaTensorCoeffs(i, i, i);
        rigidBody.setInertiaTensor(inertia);
        rigidBody.setDamping(0.99f, 0.8f);
        sphere.body = &rigidBody;
        sphere.radius = radius;

        rigidBody.calculateDerivedData();
        sphere.calculateInternals();
    }
};