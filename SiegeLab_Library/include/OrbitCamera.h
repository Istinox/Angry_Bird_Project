#pragma once
#include "ICameraController.h"
#include "InputSnapshot.h"
#include <raylib.h>

class OrbitCamera : public ICameraController
{
public:
	OrbitCamera(Vector3 target_, float distance_, float rotationSpeed_);

	void Update(const InputSnapshot& input_, float dt_) override;
	Camera3D GetCamera() const override;
	void Reset() override;

	void SetYaw(float yaw_);
	void SetYawPitch(float yaw_, float pitch_);
	void SetDistance(float distance_);
	void SetPitchLimits(float minPitch_, float maxPitch_);
	void SetDistanceLimits(float minDistance_, float maxDistance_);
	void SetZoomSpeed(float zoomSpeed_);

	float GetYaw() const { return m_yaw; }
	float GetPitch() const { return m_pitch; }
	float GetDistance() const { return m_distance; }
	Vector3 GetTarget() const { return m_target; }
	Vector3 GetPosition() const;

	float ClampAxis(float axis);

private:
	float ClampPitch(float pitch_) const;
	float ClampDistance(float distance_) const;

	Vector3 m_target;
	float m_rotationSpeed;
	float m_zoomSpeed;
	float m_yaw = 0.0f;
	float m_pitch = 0.0f;
	float m_distance = 0.0f;
	float m_minPitch;
	float m_maxPitch;
	float m_minDistance;
	float m_maxDistance;
	float m_initialPitch = 0.0f;
	float m_initialDistance = 0.0f;
};
