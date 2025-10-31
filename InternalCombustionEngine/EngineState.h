#pragma once

struct EngineState {
    double rotationSpeed = 0.0;     // V, рад/с
    double temperature = 0.0;       // T, °C  
    double time = 0.0;              // модельное время, сек

    EngineState() = default;

    EngineState(double speed, double temp, double t)
        : rotationSpeed(speed), temperature(temp), time(t) {
    }
};

