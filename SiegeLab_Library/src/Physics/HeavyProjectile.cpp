#include "Physics/HeavyProjectile.h"

void HeavyProjectile::configurePhysics()
{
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
