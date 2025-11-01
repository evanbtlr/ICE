#pragma once

#include "CombustionEngine.h"
#include <memory>

class EngineFactory {

public: 
	static std::unique_ptr<CombustionEngine> createDefaultEngine(double ambientTemperature);

    static std::unique_ptr<CombustionEngine> createCustomEngine(
        double ambientTemperature,
        double inertia,
        double overheatTemp,
        double heatingCoeffTorque,
        double heatingCoeffRotation,
        double coolingCoeff,
        const TorqueCurve& torqueCurve);

    static std::unique_ptr<CombustionEngine> createFastOverheatingEngine(double ambientTemperature);

};

