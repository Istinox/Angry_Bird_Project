#pragma once
#include <vector>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h> // cyclone::CollisionSphere
#include <cyclone/contacts.h>

#include "../EntityId.h"
#include "PhysicsRegistration.h"

class PhysicsWorld
{
public:
	void registerSphere(EntityId id, cyclone::RigidBody& body, cyclone::CollisionSphere& sphere);
	void registerBox(EntityId id, cyclone::RigidBody& body, cyclone::CollisionBox& box);
	void registerPlane(cyclone::CollisionPlane& plane);
	void step(double deltaTime);
	void unregisterObject(EntityId id);

	// Vérifie si la masse inverse est strictement positive (corps mobile).
	bool isRigidBodyValid(const cyclone::RigidBody* rigidBody) const;

	// false si le buffer de contacts a été rempli avant d'avoir testé toutes les paires
	bool isDetectionComplete() const { return detectionComplete; }

private:
	static constexpr unsigned int MaxContacts = 256;

	void store(const PhysicsRegistration& registration);
	void refreshColliders();
	void detectContacts(cyclone::CollisionData& data);

	std::vector<PhysicsRegistration> physicsRegistrations;
	std::vector<cyclone::CollisionPlane*> collisionPlanes;
	std::vector<cyclone::Contact> contacts = std::vector<cyclone::Contact>(MaxContacts);
	cyclone::ContactResolver contactResolver{ 1u }; // 1u = 1 unsigned
	bool detectionComplete = true;
};