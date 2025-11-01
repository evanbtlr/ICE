#pragma once

#include "TorqueCurve.h"
#include "SimulationConfig.h"

namespace DefaultEngineConfig {
    static constexpr double INERTIA = 10.0;
    static constexpr double OVERHEAT_TEMP = 110.0;
    static constexpr double HEATING_COEFF_TORQUE = 0.01;
    static constexpr double HEATING_COEFF_ROTATION = 0.0001;
    static constexpr double COOLING_COEFF = 0.1;

    /// <summary>
    /// Создание хараткеристики крутящего момента (по умолчанию)
    /// </summary>
    /// <returns>Крутящий момент</returns>
    static TorqueCurve createDefaultTorqueCurve() {
        TorqueCurve curve;
        curve.addPoint(0, 20);
        curve.addPoint(75, 75);
        curve.addPoint(150, 100);
        curve.addPoint(200, 105);
        curve.addPoint(250, 75);
        curve.addPoint(300, 0);
        return curve;
    }

    /// <summary>
    /// Создание конфигурации симуляции (по умолчанию)
    /// </summary>
    /// <returns>Конфигурация симуляции</returns>
    static SimulationConfig createDefaultSimulationConfig() {
        SimulationConfig config;
        config.timeStep = 0.01;
        config.maxSimulationTime = 1000.0;
        config.velocityEpsilon = 0.001;
        config.maxIterations = 100000;
        return config;
    }

}

