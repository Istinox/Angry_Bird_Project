#include "OrbitCamera.h"
#include <algorithm>
#include <cmath>

constexpr float DefaultPitch = 20.0f;
constexpr float DefaultMinPitch = 5.0f;
constexpr float DefaultMaxPitch = 85.0f;
constexpr float DefaultMinDistance = 4.0f;
constexpr float DefaultMaxDistance = 25.0f;
constexpr float DefaultZoomSpeed = 25.0f;
constexpr float DefaultFovY = 45.0f;
constexpr float FullTurn = 360.0f;

float OrbitCamera::ClampAxis(float axis) {
	return std::clamp(axis, -1.0f, 1.0f);
}

OrbitCamera::OrbitCamera(Vector3 target_, float distance_, float rotationSpeed_) :
	m_target(target_),
	m_rotationSpeed(rotationSpeed_),
	m_zoomSpeed(DefaultZoomSpeed),
	m_minPitch(DefaultMinPitch),
	m_maxPitch(DefaultMaxPitch),
	m_minDistance(DefaultMinDistance),
	m_maxDistance(DefaultMaxDistance)
{
	SetYawPitch(0.0f, DefaultPitch);
	m_initialPitch = m_pitch;

	SetDistance(distance_);
	m_initialDistance = m_distance;
}

void OrbitCamera::Update(const InputSnapshot& input_, float dt_) {
	const float turn = m_rotationSpeed * dt_;
	const float yaw = m_yaw + ClampAxis(input_.orbitYawAxis) * turn;
	const float pitch = m_pitch + ClampAxis(input_.orbitPitchAxis) * turn;
	const float zoom = ClampAxis(input_.zoomAxis) * m_zoomSpeed * dt_;

	SetYawPitch(yaw, pitch);
	SetDistance(m_distance - zoom);
}

Camera3D OrbitCamera::GetCamera() const {
	Camera3D camera{};

	camera.position = GetPosition();
	camera.target = m_target;
	camera.up = { 0.0f, 1.0f, 0.0f };
	camera.fovy = DefaultFovY;
	camera.projection = CAMERA_PERSPECTIVE;
	return camera;
}

void OrbitCamera::Reset() {
	SetYawPitch(0.0f, m_initialPitch);
	SetDistance(m_initialDistance);
}

void OrbitCamera::SetYaw(float yaw_)
{
	m_yaw = std::fmod(yaw_, FullTurn);
}

void OrbitCamera::SetYawPitch(float yaw_, float pitch_) {
	m_yaw = std::fmod(yaw_, FullTurn);
	m_pitch = ClampPitch(pitch_);
}

void OrbitCamera::SetDistance(float distance_) {
	m_distance = ClampDistance(distance_);
}

void OrbitCamera::SetPitchLimits(float minPitch_, float maxPitch_) {
	m_minPitch = minPitch_;
	m_maxPitch = maxPitch_;
	m_pitch = ClampPitch(m_pitch);
}

void OrbitCamera::SetDistanceLimits(float minDistance_, float maxDistance_) {
	m_minDistance = minDistance_;
	m_maxDistance = maxDistance_;
	m_distance = ClampDistance(m_distance);
}

void OrbitCamera::SetZoomSpeed(float zoomSpeed_) {
	m_zoomSpeed = zoomSpeed_;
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

float OrbitCamera::ClampPitch(float pitch_) const {
	return std::clamp(pitch_, m_minPitch, m_maxPitch);
}

float OrbitCamera::ClampDistance(float distance_) const {
	return std::clamp(distance_, m_minDistance, m_maxDistance);
}
