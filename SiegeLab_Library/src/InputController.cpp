#include "InputController.h"
#include <raylib.h>

float InputController::readAxis(int negativeKey, int positiveKey)
{
	float axisValue = 0.0f;
	if (IsKeyDown(negativeKey)) axisValue -= 1.f;
	if (IsKeyDown(positiveKey)) axisValue += 1.f;
    
	return axisValue;
}
    
InputSnapshot InputController::capture()
{
	InputSnapshot cameraInput;

	// input launcher
	inputLauncher.yawAxis = readAxis(KEY_A, KEY_D);
	inputLauncher.pitchAxis = readAxis(KEY_S, KEY_Z);
	inputLauncher.speedAxis = readAxis(KEY_Q, KEY_E);
	inputLauncher.selectTypeStandard = IsKeyPressed(KEY_ONE);
	inputLauncher.selectTypeHeavy = IsKeyPressed(KEY_TWO);

	// cameraInput
	cameraInput.orbitYawAxis = readAxis(KEY_LEFT, KEY_RIGHT);
	cameraInput.orbitPitchAxis = readAxis(KEY_DOWN, KEY_UP);
	cameraInput.zoomAxis = readAxis(KEY_S, KEY_Z);
	cameraInput.moveForwardAxis = readAxis(KEY_K, KEY_I);
	cameraInput.moveRightAxis = readAxis(KEY_J, KEY_L);
	cameraInput.moveUpAxis = readAxis(KEY_U, KEY_O);
	cameraInput.switchCameraRequested = IsKeyPressed(KEY_TAB);

	return cameraInput;
}
