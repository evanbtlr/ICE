#include "CombustionEngine.h"

#include <stdexcept>
#include <cmath>

CombustionEngine::CombustionEngine(
    double initialTemperature,
    double inertia,
    double overheatTemp,
    double heatingCoeffTorque,
    double heatingCoeffRotation,
    double coolingCoeff,
    const TorqueCurve& torqueCurve)
    : m_inertia(inertia),
    m_overheatTemp(overheatTemp),
    m_heatingCoeffTorque(heatingCoeffTorque),
    m_heatingCoeffRotation(heatingCoeffRotation),
    m_coolingCoeff(coolingCoeff),
    m_torqueCurve(torqueCurve) {

    initialize(initialTemperature);
}

void CombustionEngine::initialize(double initialTemperature) {
    if (!validateParameters()) {
        throw std::invalid_argument("Invalid engine parameters");
    }

    // Инициализация состояния
    m_state.rotationSpeed = 0.0;
    m_state.temperature = initialTemperature;
    m_state.time = 0.0;
}

double CombustionEngine::getTorque(double velocity) const {
    return m_torqueCurve.getTorque(velocity);
}

double CombustionEngine::getInertia() const {
    return m_inertia;
}

double CombustionEngine::getOverheatTemperature() const {
    return m_overheatTemp;
}

std::pair<double, double> CombustionEngine::getHeatingCoefficients() const {
    return { m_heatingCoeffTorque, m_heatingCoeffRotation };
}

double CombustionEngine::getCoolingCoefficient() const {
    return m_coolingCoeff;
}

bool CombustionEngine::validateParameters() const {
    // Проверка момента инерции
    if (m_inertia <= 0) {
        return false;
    }

    // Проверка температуры перегрева
    if (m_overheatTemp <= 0) {
        return false;
    }

    // Проверка коэффициентов (могут быть положительными или отрицательными в зависимости от физики)
    if (std::isnan(m_heatingCoeffTorque) || std::isnan(m_heatingCoeffRotation) ||
        std::isnan(m_coolingCoeff)) {
        return false;
    }

    // Проверка характеристики момента
    if (m_torqueCurve.isEmpty()) {
        return false;
    }

    // ...

    return true;
}