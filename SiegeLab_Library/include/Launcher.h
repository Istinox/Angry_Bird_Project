#pragma once
#include "ShotSettings.h"
#include "InputController.h"

class Launcher
{
public:
	Launcher(Vector3 origin_);
	Launcher() = default;

	void aim(const InputController::InputLauncher& input);
	ShotSettings shotSettings(float azimuth_, float elevation_) const;

	void setAimParameters(float azimuth_, float elevation_, float speed_);
	float getAzimuth() const;
	float getElevation() const;
	float getSpeed() const;

private:
	float azimuth = 0.0f; // yaw
	float elevation = 0.0f; // pitch
	float speed = 0.0f;
	Vector3 origin = { 0,0,0 };
	ProjectileKind projectileKind{ ProjectileKind::TypeStandard };

	static constexpr float MIN_YAW	 = -30.f;
	static constexpr float MAX_YAW   = 30.f;
	static constexpr float MIN_PITCH = 5.f;
	static constexpr float MAX_PITCH = 55.f;
	static constexpr float MIN_SPEED = 8.f;
	static constexpr float MAX_SPEED = 22.f;
};

