#pragma once

#include <string>

/// <summary>
/// Базовый класс результата теста
/// </summary>
class TestResult {

protected:
    bool m_success = false;
    std::string m_errorMessage;

public:
    virtual ~TestResult() = default;

    bool success() const { return m_success; }
    const std::string& errorMessage() const { return m_errorMessage; }

protected:
    TestResult(bool success = true) : m_success(success) {}
    TestResult(const std::string& error) : m_success(false), m_errorMessage(error) {}

};

/// <summary>
/// Результат теста на перегрев
/// </summary>
class  OverheatTestResult : public TestResult {

private:
    double m_timeToOverheat = 0.0;          // Время до перегрева в секундах
    double m_finalTemperature = 0.0;        // Температура в момент остановки
    double m_finalVelocity = 0.0;           // Скорость в момент остановки

public:
    OverheatTestResult() : TestResult(true) {}

    OverheatTestResult(double time, double temp, double velocity)
        : TestResult(true), m_timeToOverheat(time), m_finalTemperature(temp), m_finalVelocity(velocity) {
    }

    OverheatTestResult(const std::string& error) : TestResult(error) {}

    double timeToOverheat() const { return m_timeToOverheat; }
    double finalTemperature() const { return m_finalTemperature; }
    double finalVelocity() const { return m_finalVelocity; }

};

/// <summary>
/// Результат теста на максимальную мощность
/// </summary>
class  MaxPowerTestResult : public TestResult {

private:
    double m_maxPower = 0.0;                // Максимальная мощность в кВт
    double m_maxPowerVelocity = 0.0;        // Скорость при максимальной мощности (рад/с)
    double m_maxPowerTorque = 0.0;          // Момент при максимальной мощности (Н·м)
    double m_finalVelocity = 0.0;           // Конечная скорость двигателя

public:
    MaxPowerTestResult() : TestResult(true) {}

    MaxPowerTestResult(double power, double velocity, double torque, double finalVel)
        : TestResult(true), m_maxPower(power), m_maxPowerVelocity(velocity),
        m_maxPowerTorque(torque), m_finalVelocity(finalVel) {
    }
    MaxPowerTestResult(const std::string& error) : TestResult(error) {}

    double maxPower() const { return m_maxPower; }
    double maxPowerVelocity() const { return m_maxPowerVelocity; }
    double maxPowerTorque() const { return m_maxPowerTorque; }
    double finalVelocity() const { return m_finalVelocity; }

};
