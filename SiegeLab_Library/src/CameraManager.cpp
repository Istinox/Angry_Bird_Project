#include "CameraManager.h"

void CameraManager::SetActive(ICameraController* _controller) {
    m_active = _controller;
}

void CameraManager::Update(const InputSnapshot& _input, float _dt) {
    if (m_active != nullptr) {
        m_active->Update(_input, _dt);
    }
}

Camera3D CameraManager::GetCamera() const {
    if (m_active == nullptr) {
        return Camera3D{};
    }
    return m_active->GetCamera();
}
