#pragma once

#include <string>

/// <summary>
/// Базовый результат теста
/// </summary>
struct TestResult {
    bool success = false;
    std::string errorMessage;

    TestResult(bool success = true) : success(success) {}
    TestResult(const std::string& error) : success(false), errorMessage(error) {}
};

/// <summary>
/// Результат теста на перегрев
/// </summary>
struct OverheatTestResult : TestResult {
    double timeToOverheat = 0.0;        // Время до перегрева в секундах
    double finalTemperature = 0.0;      // Температура в момент остановки
    double finalVelocity = 0.0;         // Скорость в момент остановки

    OverheatTestResult() = default;
    OverheatTestResult(double time, double temp, double velocity)
        : timeToOverheat(time), finalTemperature(temp), finalVelocity(velocity) {
    }
};

/// <summary>
/// Результат теста на максимальную мощность
/// </summary>
struct MaxPowerTestResult : TestResult {
    double maxPower = 0.0;              // Максимальная мощность в кВт
    double maxPowerVelocity = 0.0;      // Скорость при максимальной мощности (рад/с)
    double maxPowerTorque = 0.0;        // Момент при максимальной мощности (Н·м)
    double finalVelocity = 0.0;         // Конечная скорость двигателя

    MaxPowerTestResult() = default;
    MaxPowerTestResult(double power, double velocity, double torque, double finalVel)
        : maxPower(power), maxPowerVelocity(velocity),
        maxPowerTorque(torque), finalVelocity(finalVel) {
    }
};
