#include "EngineFactory.h"
#include "DefaultEngineConfig.h"

std::unique_ptr<CombustionEngine> EngineFactory::createDefaultEngine(double ambientTemperature) {
    auto torqueCurve = DefaultEngineConfig::createDefaultTorqueCurve();

    return std::make_unique<CombustionEngine>(
        ambientTemperature,
        DefaultEngineConfig::INERTIA,
        DefaultEngineConfig::OVERHEAT_TEMP,
        DefaultEngineConfig::HEATING_COEFF_TORQUE,
        DefaultEngineConfig::HEATING_COEFF_ROTATION,
        DefaultEngineConfig::COOLING_COEFF,
        torqueCurve
    );
}

std::unique_ptr<CombustionEngine> EngineFactory::createCustomEngine(
    double ambientTemperature,
    double inertia,
    double overheatTemp,
    double heatingCoeffTorque,
    double heatingCoeffRotation,
    double coolingCoeff,
    const TorqueCurve& torqueCurve) {

    return std::make_unique<CombustionEngine>(
        ambientTemperature,
        inertia,
        overheatTemp,
        heatingCoeffTorque,
        heatingCoeffRotation,
        coolingCoeff,
        torqueCurve
    );
}

std::unique_ptr<CombustionEngine> EngineFactory::createFastOverheatingEngine(double ambientTemperature) {
    TorqueCurve curve;
    curve.addPoint(0, 150);     // Высокий момент для быстрого нагрева
    curve.addPoint(300, 100);

    return std::make_unique<CombustionEngine>(
        ambientTemperature,
        5.0,                    // Меньший момент инерции
        80.0,                   // Низкая температура перегрева
        0.05,                   // Высокий коэффициент нагрева от момента
        0.001,                  // Высокий коэффициент нагрева от скорости
        0.01,                   // Низкий коэффициент охлаждения
        curve
    );
}