#include "Physics/PhysicsWorld.h"
#include <cstddef>

using Detector = cyclone::CollisionDetector;
using Sphere = cyclone::CollisionSphere;
using Box = cyclone::CollisionBox;
using Plane = cyclone::CollisionPlane;
using Data = cyclone::CollisionData;

void detectPair(const PhysicsRegistration& first, const PhysicsRegistration& second, Data& data)
{
	const bool firstIsBox = first.type == ColliderType::Box;
	const bool secondIsBox = second.type == ColliderType::Box;

	if (firstIsBox && secondIsBox)
		Detector::boxAndBox(static_cast<const Box&>(*first.collisionPtr),
			static_cast<const Box&>(*second.collisionPtr), &data);
	else if (firstIsBox)
		Detector::boxAndSphere(static_cast<const Box&>(*first.collisionPtr),
			static_cast<const Sphere&>(*second.collisionPtr), &data);
	else if (secondIsBox)
		Detector::boxAndSphere(static_cast<const Box&>(*second.collisionPtr),
			static_cast<const Sphere&>(*first.collisionPtr), &data);
	else
		Detector::sphereAndSphere(static_cast<const Sphere&>(*first.collisionPtr),
			static_cast<const Sphere&>(*second.collisionPtr), &data);
}

void detectPlane(const PhysicsRegistration& object, const Plane& plane, Data& data)
{
	if (object.type == ColliderType::Box)
		Detector::boxAndHalfSpace(static_cast<const Box&>(*object.collisionPtr), plane, &data);
	else
		Detector::sphereAndHalfSpace(static_cast<const Sphere&>(*object.collisionPtr), plane, &data);
}

void PhysicsWorld::registerSphere(EntityId id, cyclone::RigidBody& body, cyclone::CollisionSphere& sphere)
{
	sphere.body = &body;
	store({ .id = id, .bodyPtr = &body, .collisionPtr = &sphere, .type = ColliderType::Sphere });
}

void PhysicsWorld::registerBox(EntityId id, cyclone::RigidBody& body, cyclone::CollisionBox& box)
{
	box.body = &body;
	store({ .id = id, .bodyPtr = &body, .collisionPtr = &box, .type = ColliderType::Box });
}

void PhysicsWorld::registerPlane(cyclone::CollisionPlane& plane)
{
	collisionPlanes.push_back(&plane);
}

void PhysicsWorld::store(const PhysicsRegistration& registration)
{
	const std::size_t slot = registration.id.slot;
	if (slot >= physicsRegistrations.size())
		physicsRegistrations.resize(slot + 1);

	// Nécessaire pour les corps fixes, qui ne sont jamais intégrés
	registration.bodyPtr->calculateDerivedData();
	physicsRegistrations[slot] = registration;
}

void PhysicsWorld::unregisterObject(EntityId id)
{
	if (id.slot < physicsRegistrations.size() && physicsRegistrations[id.slot].id == id)
		physicsRegistrations[id.slot] = {};
}

void PhysicsWorld::step(double deltaTime)
{
	detectionComplete = true;
	if (deltaTime <= 0.0)
		return;

	const auto duration = static_cast<cyclone::real>(deltaTime);
	for (PhysicsRegistration& registration : physicsRegistrations)
		if (isRigidBodyValid(registration.bodyPtr))
			registration.bodyPtr->integrate(duration);

	refreshColliders();

	cyclone::CollisionData data {
		.contactArray = contacts.data(), 
		.friction = static_cast<cyclone::real>(0.9), 
		.restitution = static_cast<cyclone::real>(0.2),
		.tolerance = static_cast<cyclone::real>(0.1) 
	};

	data.reset(MaxContacts);

	detectContacts(data);
	if (data.contactCount == 0) return;

	const unsigned iterations = data.contactCount * 4;
	contactResolver.setIterations(iterations, iterations);
	contactResolver.resolveContacts(contacts.data(), data.contactCount, duration);

	for (PhysicsRegistration& registration : physicsRegistrations)
		if (isRigidBodyValid(registration.bodyPtr))
			registration.bodyPtr->calculateDerivedData();

	refreshColliders();
}

void PhysicsWorld::refreshColliders()
{
	for (PhysicsRegistration& registration : physicsRegistrations)
	{
		if (!registration.bodyPtr) continue;
		registration.collisionPtr->calculateInternals();
	}
}

void PhysicsWorld::detectContacts(cyclone::CollisionData& data)
{
	for (std::size_t i = 0; i < physicsRegistrations.size(); ++i)
	{
		const PhysicsRegistration& first = physicsRegistrations[i];
		if (!first.bodyPtr) continue;

		// Détection des collisions
		for (std::size_t j = i + 1; j < physicsRegistrations.size(); ++j)
		{
			const PhysicsRegistration& second = physicsRegistrations[j];
			if (!second.bodyPtr || !isRigidBodyValid(first.bodyPtr) || !isRigidBodyValid(second.bodyPtr)) continue;

			if (!data.hasMoreContacts()) {
				detectionComplete = false;
				return;
			}

			detectPair(first, second, data);
		}

		if (!isRigidBodyValid(first.bodyPtr)) continue;

		// Détection des planes
		for (const cyclone::CollisionPlane* plane : collisionPlanes)
		{
			if (!data.hasMoreContacts()) {
				detectionComplete = false;
				return;
			}
			detectPlane(first, *plane, data);
		}
	}
}

bool PhysicsWorld::isRigidBodyValid(const cyclone::RigidBody* rigidBody) const
{
	return rigidBody && rigidBody->getInverseMass() > 0;
}