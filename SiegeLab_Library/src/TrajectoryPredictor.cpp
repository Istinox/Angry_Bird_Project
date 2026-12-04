#include "TrajectoryPredictor.h"

#include <cmath>
#include <cstddef>
#include <optional>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>
#include <cyclone/core.h>


constexpr unsigned kMaxContacts = 8;

cyclone::Vector3 ToCyclone(::Vector3 v_)
{
	return cyclone::Vector3(v_.x, v_.y, v_.z);
}

Vector3 ToRaylib(const cyclone::Vector3& v_)
{
	return ::Vector3{ static_cast<float>(v_.x), static_cast<float>(v_.y),
		static_cast<float>(v_.z) };
}

class GhostBody
{
public:
	GhostBody(Vector3 origin_, ::Vector3 velocity_,
		const GhostProfile& profile_)
	{
		m_body.setMass(profile_.mass);
		m_body.setPosition(ToCyclone(origin_));
		m_body.setVelocity(ToCyclone(velocity_));
		m_body.setRotation(cyclone::Vector3(0.0f, 0.0f, 0.0f));
		m_body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
		m_body.setAcceleration(ToCyclone(profile_.gravity));
		m_body.setDamping(profile_.damping, 1.0f);

		const float inertia =
			0.4f * profile_.mass * profile_.radius * profile_.radius;
		cyclone::Matrix3 tensor;
		tensor.setDiagonal(inertia, inertia, inertia);
		m_body.setInertiaTensor(tensor);

		m_body.setCanSleep(false);
		m_body.setAwake(true);
		m_body.clearAccumulators();
		m_body.calculateDerivedData();

		m_sphere.body = &m_body;
		m_sphere.radius = profile_.radius;
		m_sphere.calculateInternals();
	}

	GhostBody(const GhostBody&) = delete;
	GhostBody& operator=(const GhostBody&) = delete;

	void step(float dt_)
	{
		m_body.integrate(dt_);
		m_sphere.calculateInternals();
	}

	::Vector3 position() const { return ToRaylib(m_body.getPosition()); }
	const cyclone::CollisionSphere& sphere() const { return m_sphere; }

private:
	cyclone::RigidBody m_body;
	cyclone::CollisionSphere m_sphere;
};

struct GhostObstacle
{
	cyclone::RigidBody body;
	cyclone::CollisionBox box;
};

void ConfigureObstacle(GhostObstacle& obstacle_,
	const ObstacleSnapshot& snapshot_)
{
	cyclone::RigidBody& body = obstacle_.body;

	body.setInverseMass(0.0f);
	body.setInverseInertiaTensor(cyclone::Matrix3());
	body.setPosition(ToCyclone(snapshot_.center));
	const float halfAngle = snapshot_.yawDegrees * DEG2RAD * 0.5f;
	body.setOrientation(std::cos(halfAngle), 0.0f, std::sin(halfAngle), 0.0f);
	body.calculateDerivedData();

	obstacle_.box.body = &body;
	obstacle_.box.halfSize = ToCyclone(snapshot_.halfSize);
	obstacle_.box.calculateInternals();
}

std::vector<GhostObstacle> BuildObstacles(
	std::span<const ObstacleSnapshot> snapshots_)
{
	std::vector<GhostObstacle> obstacles(snapshots_.size());
	for (std::size_t i = 0; i < snapshots_.size(); ++i) {
		ConfigureObstacle(obstacles[i], snapshots_[i]);
	}
	return obstacles;
}

struct GhostHit
{
	GhostHitKind kind = GhostHitKind::None;
	int obstacleIndex = -1;
	Vector3 point{ 0.0f, 0.0f, 0.0f };
	float penetration = 0.0f;
};

cyclone::CollisionData MakeCollisionData(cyclone::Contact* contacts_)
{
	cyclone::CollisionData data;
	data.contactArray = contacts_;
	data.friction = 0.0f;
	data.restitution = 0.0f;
	data.tolerance = 0.0f;
	data.reset(kMaxContacts);
	return data;
}

GhostHit MakeHit(GhostHitKind kind_, int index_, const cyclone::Contact& c_)
{
	return GhostHit{ kind_, index_, ToRaylib(c_.contactPoint),
		static_cast<float>(c_.penetration) };
}

std::optional<GhostHit> TestGround(const GhostBody& ghost_)
{
	cyclone::Contact contacts[kMaxContacts];
	cyclone::CollisionData data = MakeCollisionData(contacts);

	cyclone::CollisionPlane ground;
	ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
	ground.offset = 0.0f;

	if (cyclone::CollisionDetector::sphereAndHalfSpace(
		ghost_.sphere(), ground, &data) == 0) {
		return std::nullopt;
	}
	return MakeHit(GhostHitKind::Ground, -1, contacts[0]);
}

std::optional<GhostHit> TestObstacle(const GhostBody& ghost_,
	const GhostObstacle& obstacle_, int index_)
{
	cyclone::Contact contacts[kMaxContacts];
	cyclone::CollisionData data = MakeCollisionData(contacts);

	if (cyclone::CollisionDetector::boxAndSphere(
		obstacle_.box, ghost_.sphere(), &data) == 0) {
		return std::nullopt;
	}
	return MakeHit(GhostHitKind::Obstacle, index_, contacts[0]);
}

std::optional<GhostHit> FindDeepestContact(const GhostBody& ghost_,
	const std::vector<GhostObstacle>& obstacles_)
{
	std::optional<GhostHit> best = TestGround(ghost_);
	for (std::size_t i = 0; i < obstacles_.size(); ++i) {
		const auto hit = TestObstacle(ghost_, obstacles_[i],
			static_cast<int>(i));
		if (hit && (!best || hit->penetration > best->penetration)) {
			best = hit;
		}
	}
	return best;
}

::Vector3 InitialVelocity(const ShotSettings& settings_)
{
	return ::Vector3 { 
		settings_.direction.x * settings_.speed,
		settings_.direction.y * settings_.speed,
		settings_.direction.z * settings_.speed 
	};
}

GhostProfile MakeGhostProfile(ProjectileKind kind_)
{
	GhostProfile profile;
	if (kind_ == ProjectileKind::TypeHeavy) {
		profile.mass = 2.0f;
		profile.radius = 0.36f;
	}
	return profile;
}

TrajectoryPredictor::TrajectoryPredictor(float timeStep_, int maxSteps_)
	: m_timeStep(timeStep_), m_maxSteps(maxSteps_)
{
}

TrajectoryResult TrajectoryPredictor::predictUntilFirstContact(
	const ShotSettings& settings_,
	std::span<const ObstacleSnapshot> obstacles_) const
{
	return predictUntilFirstContact(settings_,
		MakeGhostProfile(settings_.projectileKind), obstacles_);
}

TrajectoryResult TrajectoryPredictor::predictUntilFirstContact(
	const ShotSettings& settings_, const GhostProfile& profile_,
	std::span<const ObstacleSnapshot> obstacles_) const
{
	GhostBody ghost(settings_.origin, InitialVelocity(settings_), profile_);
	const std::vector<GhostObstacle> obstacles = BuildObstacles(obstacles_);

	TrajectoryResult result;
	result.points.reserve(static_cast<std::size_t>(m_maxSteps) + 1);
	result.points.push_back(ghost.position());

	for (int step = 1; step <= m_maxSteps; ++step) {
		ghost.step(m_timeStep);
		result.points.push_back(ghost.position());

		const auto hit = FindDeepestContact(ghost, obstacles);
		if (hit) {
			result.hitKind = hit->kind;
			result.hitStep = step;
			result.hitObstacleIndex = hit->obstacleIndex;
			result.contactPoint = hit->point;
			break;
		}
	}
	return result;
}
