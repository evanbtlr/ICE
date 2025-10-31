#include "Engine.h"

#include <cmath>

void Engine::update(double dt, double ambientTemperature) {
    // TODO: Реализовать обновление состояния по формулам из задания
    
    // Временная заглушка
    double currentTorque = getTorque(m_state.rotationSpeed);
    double acceleration = currentTorque / getInertia();

    m_state.rotationSpeed += acceleration * dt;
    m_state.time += dt;
}

double Engine::getPower() const {
    double torque = getTorque(m_state.rotationSpeed);
    return (torque * m_state.rotationSpeed) / 1000.0;
}