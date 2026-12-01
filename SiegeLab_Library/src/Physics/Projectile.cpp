#include "Physics/Projectile.h"
#include <raylib.h>
#include <cyclone/body.h>

void Projectile::fire()
{
}

void Projectile::draw()
{
	Vector3 center = { }; // le centre de la sphère
	DrawSphere(center, 0.28, { 255, 0, 0, 0 });
}

void Projectile::registerPhysics(PhysicsWorld& world)
{
	world.registerSphere(getId(), getBody(), collisionSphere);
}

void Projectile::configurePhysics()
{

}
