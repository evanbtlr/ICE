#pragma once

struct SimulationConfig {
    double timeStep = 0.01;             // Шаг по времени (сек)
    double maxSimulationTime = 3600.0;  // Максимальное время симуляции (сек)
    double velocityEpsilon = 0.001;     // Точность для определения стабилизации скорости
    int maxIterations = 1000000;        // Максимальное количество итераций

    bool isValid() const {
        return timeStep > 0 &&
            maxSimulationTime > 0 &&
            velocityEpsilon > 0 &&
            maxIterations > 0;
    }
};

