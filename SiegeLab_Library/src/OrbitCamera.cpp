#include "OrbitCamera.h"
#include <algorithm>
#include <cmath>

constexpr float DefaultPitch = 20.0f;
constexpr float DefaultMinPitch = 5.0f;
constexpr float DefaultMaxPitch = 85.0f;
constexpr float DefaultMinDistance = 4.0f;
constexpr float DefaultMaxDistance = 25.0f;
constexpr float DefaultZoomSpeed = 25.0f;
constexpr float FullTurn = 360.0f;

float ClampAxis(float axis) {
	return std::clamp(axis, -1.0f, 1.0f);
}

OrbitCamera::OrbitCamera(Vector3 _target, float _distance, float _rotationSpeed) : 
	m_target(_target), 
	m_rotationSpeed(_rotationSpeed),
	m_zoomSpeed(DefaultZoomSpeed),
	m_minPitch(DefaultMinPitch),
	m_maxPitch(DefaultMaxPitch),
	m_minDistance(DefaultMinDistance),
	m_maxDistance(DefaultMaxDistance)
{
	SetYawPitch(0.0f, DefaultPitch);
	m_initialPitch = m_pitch;
	m_initialDistance = m_distance;
}

void OrbitCamera::Update(const InputSnapshot& input, float _dt) {
	const float turn = m_rotationSpeed * _dt;
	const float yaw = m_yaw + ClampAxis(input.orbitYawAxis) * turn;
	const float pitch = m_pitch + ClampAxis(input.orbitPitchAxis) * turn;
	const float zoom = ClampAxis(input.zoomAxis) * turn;

	m_yaw = std::fmod(yaw, FullTurn);
	m_pitch = ClampPitch(pitch);
	m_distance = ClampDistance(m_distance - zoom);
}

Camera3D OrbitCamera::GetCamera() const {
	Camera3D camera{};

	camera.position = GetPosition();
	camera.target = m_target;
	camera.up = { 0.0f, 1.0f, 0.0f };
	camera.projection = CAMERA_PERSPECTIVE;
	return camera;
}

void OrbitCamera::Reset() {
	m_yaw = 0.0f;
	m_pitch = m_initialPitch;
	m_distance = m_initialDistance;
}

void OrbitCamera::SetYawPitch(float _yaw, float _pitch) {
	m_yaw = _yaw;
	m_pitch = ClampPitch(_pitch);
}

void OrbitCamera::SetDistance(float _distance) {
	m_distance = ClampDistance(_distance);
}

void OrbitCamera::SetPitchLimits(float _minPitch, float _maxPitch) {
	m_minPitch = _minPitch;
	m_maxPitch = _maxPitch;
	m_pitch = ClampPitch(m_pitch);
}

void OrbitCamera::SetDistanceLimits(float _minDistance, float _maxDistance) {
	m_minDistance = _minDistance;
	m_maxDistance = _maxDistance;
	m_distance = ClampDistance(m_distance);
}

void OrbitCamera::SetZoomSpeed(float _zoomSpeed) {
	m_zoomSpeed = _zoomSpeed;	
}

Vector3 OrbitCamera::GetPosition() const {
	const float yaw = m_yaw * DEG2RAD;
	const float pitch = m_pitch * DEG2RAD;
	const float horizontal = m_distance * std::cos(pitch);
	return { 
		m_target.x + horizontal * std::sin(yaw),
		m_target.y + m_distance * std::sin(pitch),
		m_target.z + horizontal * std::cos(yaw)
	};
}

float OrbitCamera::ClampPitch(float _pitch) const {
	return std::clamp(_pitch, m_minPitch, m_maxPitch);
}

float OrbitCamera::ClampDistance(float _distance) const{
	return std::clamp(_distance, m_minDistance, m_maxDistance);
}
