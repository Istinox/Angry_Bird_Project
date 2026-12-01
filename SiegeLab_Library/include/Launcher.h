#pragma once
#include "ShotSettings.h"
#include "InputController.h"

class Launcher
{
public:
	Launcher(Vector3 origin_);
	Launcher() = default;

	void aim(const InputController::InputLauncher& input);
	ShotSettings shotSettings(float azimuth, float yaw) const;

private:
	Vector3 origin = { 0,0,0 };
	float azimuth = 0.0f; // yaw
	float elevation = 0.0f; // pitch
	float speed = 0.0f;
	ProjectileKind projectileKind{ ProjectileKind::TypeStandard };

	static constexpr float MIN_YAW	 = -30.f;
	static constexpr float MAX_YAW   = 30.f;
	static constexpr float MIN_PITCH = 5.f;
	static constexpr float MAX_PITCH = 55.f;
	static constexpr float MIN_SPEED = 8.f;
	static constexpr float MAX_SPEED = 22.f;
};

