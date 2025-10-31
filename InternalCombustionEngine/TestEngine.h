#pragma once

#include "Engine.h"
#include "TorqueCurve.h"
#include "DefaultEngineConfig.h"

#include <iostream>

class TestEngine : public Engine {

private:
    TorqueCurve m_torqueCurve;

    double m_inertia;
    double m_overheatTemp;
    double m_heatingCoeffTorque;
    double m_heatingCoeffRotation;
    double m_coolingCoeff;

public:
    TestEngine(double initialTemperature)
        : m_torqueCurve(DefaultEngineConfig::createDefaultTorqueCurve()),
        m_inertia(DefaultEngineConfig::INERTIA),
        m_overheatTemp(DefaultEngineConfig::OVERHEAT_TEMP),
        m_heatingCoeffTorque(DefaultEngineConfig::HEATING_COEFF_TORQUE),
        m_heatingCoeffRotation(DefaultEngineConfig::HEATING_COEFF_ROTATION),
        m_coolingCoeff(DefaultEngineConfig::COOLING_COEFF) {
        m_state.temperature = initialTemperature;
    }

    double getTorque(double velocity) const override {
        return m_torqueCurve.getTorque(velocity);
    }

    double getInertia() const override { return m_inertia; }
    double getOverheatTemperature() const override { return m_overheatTemp; }

    std::pair<double, double> getHeatingCoefficients() const override {
        return { m_heatingCoeffTorque, m_heatingCoeffRotation };
    }

    double getCoolingCoefficient() const override { return m_coolingCoeff; }
};

static void testTorqueCurve() {
    std::cout << "\n=== Testing Torque Curve ===" << std::endl;

    TorqueCurve curve = DefaultEngineConfig::createDefaultTorqueCurve();

    // Тестируем интерполяцию
    std::vector<double> testVelocities = { 0, 50, 100, 175, 225, 275, 350 };

    for (double velocity : testVelocities) {
        double torque = curve.getTorque(velocity);
        std::cout << "V = " << velocity << " rad/s -> M = " << torque << " Nm" << std::endl;
    }
}

static void testEngineUpdate(double initialTemperature) {
    std::cout << "\n=== Testing Engine Update ===" << std::endl;

    TestEngine engine(initialTemperature);

    // Пошаговая симуляция
    for (int i = 0; i < 5; ++i) {
        engine.update(0.1, initialTemperature); // Шаг 0.1 сек

        const auto& state = engine.getState();
        std::cout << "Time: " << state.time
            << "s, V: " << state.rotationSpeed
            << " rad/s, T: " << std::round(state.temperature * 10) / 10
            << " C, P: " << std::round(engine.getPower() * 1000) / 1000 << " kW" << std::endl;
    }
}