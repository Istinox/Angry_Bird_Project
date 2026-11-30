#include "FreeCamera.h"
#include <algorithm>
#include <cmath>
#include <raylib.h>

constexpr float kMaxPitch = 85.0f;
constexpr float kFullTurn = 360.0f;
constexpr float kFieldOfView = 45.0f;
constexpr float kEpsilon = 1e-6f;

float FreeCamera::ClampAxis(float _axis) {
  return std::clamp(_axis, -1.0f, 1.0f);
}

FreeCamera::FreeCamera(::Vector3 _position, float _moveSpeed, float _rotationSpeed) : 
      m_Position(_position),
      m_InitialPosition(_position),
      m_MoveSpeed(_moveSpeed),
      m_RotationSpeed(_rotationSpeed) {
}

void FreeCamera::Update(const InputSnapshot& _input, float _dt) {
  const float turn = m_RotationSpeed * _dt;
  const float yaw = m_yaw + ClampAxis(_input.orbitYawAxis) * turn;
  const float pitch = m_pitch + ClampAxis(_input.orbitPitchAxis) * turn;

  m_yaw = std::fmod(yaw, kFullTurn);
  m_pitch = std::clamp(pitch, -kMaxPitch, kMaxPitch);
  Move(_input, _dt);
}

Camera3D FreeCamera::GetCamera() const {
  const ::Vector3 forward = GetForward();
  
  Camera3D camera{};
  
  camera.position = m_Position;
  camera.target = {m_Position.x + forward.x, m_Position.y + forward.y,m_Position.z + forward.z };
  camera.up = {0.0f, 1.0f, 0.0f};
  camera.fovy = kFieldOfView;
  camera.projection = CAMERA_PERSPECTIVE;
  
  return camera;
}

void FreeCamera::Reset() {
  m_Position = m_InitialPosition;
  m_yaw = 0.0f;
  m_pitch = 0.0f;
}

void FreeCamera::SetYawPitch(float _yaw, float _pitch) {
  m_yaw = _yaw;
  m_pitch = std::clamp(_pitch, -kMaxPitch, kMaxPitch);
}

Vector3 FreeCamera::GetForward() const {
  const float yaw = m_yaw * DEG2RAD;
  const float pitch = m_pitch * DEG2RAD;
  return {std::sin(yaw) * std::cos(pitch), std::sin(pitch),-std::cos(yaw) * std::cos(pitch) };
}

Vector3 FreeCamera::GetRight() const {
  const float yaw = m_yaw * DEG2RAD;
  return {std::cos(yaw), 0.0f, std::sin(yaw)};
}

void FreeCamera::Move(const InputSnapshot& _input, float _dt) {
   const ::Vector3 forward = GetForward();
   const ::Vector3 right = GetRight();
   const float f = ClampAxis(_input.moveForwardAxis) * _dt;
   const float r = ClampAxis(_input.moveRightAxis) * _dt;
   const float x = forward.x * f + right.x * r;
   const float y = forward.y * f + ClampAxis(_input.moveUpAxis) * _dt;
   const float z = forward.z * f + right.z * r;
   const float length = std::sqrt(x * x + y * y + z * z);
   
   if (length < kEpsilon) {
     return;
   }
   
   const float scale = m_MoveSpeed * _dt / std::max(length, 1.0f);
   
   m_Position.x += x * scale;
   m_Position.y += y * scale;
   m_Position.z += z * scale;
}
