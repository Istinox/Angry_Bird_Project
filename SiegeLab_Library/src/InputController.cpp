#include "InputController.h"
#include <raylib.h>

float InputController::ReadAxis(int negativeKey, int positiveKey)
{
	float axisValue = 0.0f;
	if (IsKeyDown(negativeKey)) axisValue -= 1.f;
	if (IsKeyDown(positiveKey)) axisValue += 1.f;
    
	return axisValue;
}
    
InputSnapshot InputController::Capture()
{
	InputSnapshot cameraInput;

	// cameraInput
	cameraInput.orbitYawAxis = ReadAxis(KEY_LEFT, KEY_RIGHT);
	cameraInput.orbitPitchAxis = ReadAxis(KEY_DOWN, KEY_UP);
	cameraInput.zoomAxis = ReadAxis(KEY_S, KEY_Z);
	cameraInput.moveForwardAxis = ReadAxis(KEY_K, KEY_I);
	cameraInput.moveRightAxis = ReadAxis(KEY_J, KEY_L);
	cameraInput.moveUpAxis = ReadAxis(KEY_U, KEY_O);
	cameraInput.switchCameraRequested = IsKeyPressed(KEY_TAB);

	return cameraInput;
}

void InputController::CaptureCanonKeys()
{
	// input launcher
	inputLauncher.yawAxis = ReadAxis(KEY_A, KEY_D);
	inputLauncher.pitchAxis = ReadAxis(KEY_S, KEY_Z);
	inputLauncher.speedAxis = ReadAxis(KEY_Q, KEY_E);
	inputLauncher.selectTypeStandard = IsKeyPressed(KEY_ONE);
	inputLauncher.selectTypeHeavy = IsKeyPressed(KEY_TWO);
}
