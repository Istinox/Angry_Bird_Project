#include "InputController.h"
#include <raylib.h>

float KeyAxis(int _positive_key, int _negative_key) {
    const float positive = IsKeyDown(_positive_key) ? 1.0f : 0.0f;
    const float negative = IsKeyDown(_negative_key) ? 1.0f : 0.0f;
    return positive - negative;
}

InputSnapshot InputController::Capture() const {
    InputSnapshot snapshot;
    
    snapshot.orbitYawAxis = KeyAxis(KEY_RIGHT, KEY_LEFT);
    snapshot.orbitPitchAxis = KeyAxis(KEY_UP, KEY_DOWN);
    snapshot.zoomAxis = KeyAxis(KEY_PAGE_UP, KEY_PAGE_DOWN);
    snapshot.moveForwardAxis = KeyAxis(KEY_I, KEY_K);
    snapshot.moveRightAxis = KeyAxis(KEY_L, KEY_J);
    snapshot.moveUpAxis = KeyAxis(KEY_O, KEY_U);
    snapshot.switchCameraRequested = IsKeyPressed(KEY_TAB);
    
    return snapshot;
}
