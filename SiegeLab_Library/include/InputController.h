#pragma once
#include "InputSnapshot.h"

class InputController
{
public:
    struct InputLauncher {
        float yawAxis = 0.0f;
        float pitchAxis = 0.0f;
        float speedAxis = 0.0f;
        bool selectTypeStandard = false;
        bool selectTypeHeavy = false;
    };

	float ReadAxis(int negativeKey, int positiveKey);
    InputSnapshot Capture();
    void CaptureCanonKeys();

    InputLauncher inputLauncher;
};

