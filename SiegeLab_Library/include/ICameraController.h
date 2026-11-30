#pragma once
#include <raylib.h>
#include "InputSnapshot.h"

class ICameraController
{
public:
	virtual ~ICameraController() = 0;

	virtual void Update(const InputSnapshot& _input, float _dt) = 0;

	virtual Camera3D GetCamera() const = 0;

	virtual void Reset() = 0;
};

