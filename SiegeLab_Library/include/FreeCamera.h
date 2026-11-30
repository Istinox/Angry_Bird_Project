#pragma once
#include "ICameraController.h"
#include "InputSnapshot.h"

class FreeCamera : public ICameraController
{
public:
	FreeCamera(Vector3 _postion, float _moveSpeed, float _rotateSpeed);
	
	void Update(const InputSnapshot& _input, float _dt) override;
	Camera3D GetCamera() const override;
	void Reset() override;
	
	void SetYawPitch(float _yaw, float _pitch);
	
	float GetYaw() const { return m_yaw; }
	float GetPitch() const { return m_pitch; }
	Vector3 GetPostion() const { return m_Position; }
	Vector3 GetForward() const;
	Vector3 GetRight() const;

	float ClampAxis(float _axis);
	
private:
	void Move(const InputSnapshot& _input, float _dt);
	
	Vector3 m_Position;
	Vector3 m_InitialPosition;
	float m_MoveSpeed;
	float m_RotationSpeed;
	float m_yaw = 0.0f;
	float m_pitch = 0.0f;
};

