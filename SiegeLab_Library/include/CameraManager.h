#pragma once
#include <raylib.h>
#include "ICameraController.h"
#include "InputSnapshot.h"

class CameraManager : public ICameraController
{
public:
    void SetActive(ICameraController* _controller);
    void Update(const InputSnapshot& _input, float _dt) override;
    
    Camera3D GetCamera() const;
    
private:
    ICameraController* m_active = nullptr;
};

