#pragma once

struct InputSnapshot
{
	float orbitYawAxis = 0.0f;
	float orbitPitchAxis = 0.0f;
	float zoomAxis = 0.0f;
	float moveForwardAxis = 0.0f;
	float moveRightAxis = 0.0f;
	float moveUpAxis = 0.0f; 
	bool  switchCameraRequested = false;
};
