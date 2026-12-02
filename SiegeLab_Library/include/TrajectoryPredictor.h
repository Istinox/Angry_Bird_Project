#pragma once

#include <span>
#include <vector>

#include "raylib.h"
#include "ShotSettings.h"

struct GhostProfile
{
	float radius = 0.28f;
	float mass = 1.0f;
	float damping = 1.0f;
	Vector3 gravity{ 0.0f, -9.81f, 0.0f };
};

GhostProfile MakeGhostProfile(ProjectileKind kind_);

struct ObstacleSnapshot
{
	Vector3 center{ 0.0f, 0.0f, 0.0f };
	Vector3 halfSize{ 0.5f, 0.5f, 0.5f };
	Quaternion orientation{ 0.0f, 0.0f, 0.0f, 1.0f }; 
};

enum class GhostHitKind
{
	None,
	Ground,
	Obstacle
};

struct TrajectoryResult
{
	std::vector<Vector3> points;
	GhostHitKind hitKind = GhostHitKind::None;
	int hitStep = 0;          
	int hitObstacleIndex = -1;
	Vector3 contactPoint{ 0.0f, 0.0f, 0.0f };
};

class TrajectoryPredictor
{
public:
	static constexpr float kDefaultTimeStep = 1.0f / 60.0f;
	static constexpr int kDefaultMaxSteps = 360;

	explicit TrajectoryPredictor(float timeStep_ = kDefaultTimeStep,
		int maxSteps_ = kDefaultMaxSteps);

	TrajectoryResult predictUntilFirstContact(const ShotSettings& settings_,
		std::span<const ObstacleSnapshot> obstacles_ = {}) const;

	TrajectoryResult predictUntilFirstContact(const ShotSettings& settings_,
		const GhostProfile& profile_,
		std::span<const ObstacleSnapshot> obstacles_) const;

private:
	float m_timeStep;
	int m_maxSteps;
};
