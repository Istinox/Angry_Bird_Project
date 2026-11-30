#pragma once
#include "ICameraController.h"
#include "InputSnapshot.h"
#include <raylib.h>

class OrbitCamera : public ICameraController
{
public:
	OrbitCamera(Vector3 _target, float _distance, float _rotationSpeed);

	void Update(const InputSnapshot& _input, float _dt) override;
	Camera3D GetCamera() const override;
	void Reset() override;

	void SetYawPitch(float _yaw, float _dt);
	void SetDistance(float _distance);
	void SetPitchLimits(float _inPitch, float _maxPitch);
	void SetDistanceLimits(float _minDistance, float _maxDistance);
	void SetZoomSpeed(float _zoomSpeed);

	float GetYaw() const { return m_yaw; }
	float GetPitch() const { return m_pitch; }
	float GetDistance() const { return m_distance; }
	Vector3 GetTarget() const { return m_target; }
	Vector3 GetPosition() const;

private:
	float ClampPitch(float pitch) const;
	float ClampDistance(float distance) const;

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
