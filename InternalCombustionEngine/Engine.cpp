#include "Engine.h"

#include <cmath>
#include <stdexcept>

void Engine::update(double dt, double ambientTemperature) {
    if (dt <= 0) {
        throw std::invalid_argument("Time step must be positive");
    }

    double acceleration = calculateAcceleration();
    m_state.rotationSpeed += acceleration * dt;

    if (m_state.rotationSpeed < 0) {
        m_state.rotationSpeed = 0;
    }

    double temperatureChange = calculateTemperatureChange(ambientTemperature);
    m_state.temperature += temperatureChange * dt;

    m_state.time += dt;
}

double Engine::getPower() const {
    double torque = getTorque(m_state.rotationSpeed);
    return (torque * m_state.rotationSpeed) / 1000.0; // êÂò
}

void Engine::reset(double ambientTemperature) {
    m_state.rotationSpeed = 0.0;
    m_state.temperature = ambientTemperature;
    m_state.time = 0.0;
}

bool Engine::isOverheated() const {
    return m_state.temperature >= getOverheatTemperature();
}

double Engine::calculateHeatingRate() const {
    auto coof = getHeatingCoefficients();
    double currentTorque = getTorque(m_state.rotationSpeed);

    return currentTorque * coof.first + std::pow(m_state.rotationSpeed, 2) * coof.second;
}

double Engine::calculateCoolingRate(double ambientTemperature) const {
    double C = getCoolingCoefficient();
    return C * (ambientTemperature - m_state.temperature);
}

double Engine::calculateAcceleration() const {
    double currentTorque = getTorque(m_state.rotationSpeed);
    double inertia = getInertia();

    if (inertia <= 0) {
        throw std::runtime_error("Engine inertia must be positive");
    }

    return currentTorque / inertia;
}

double Engine::calculateTemperatureChange(double ambientTemperature) const {
    double heatingRate = calculateHeatingRate();
    double coolingRate = calculateCoolingRate(ambientTemperature);

    return heatingRate + coolingRate;
}