#include "MaxPowerTestStand.h"

std::unique_ptr<TestResult> MaxPowerTestStand::run() {
    return runMaxPowerTest();
}

std::unique_ptr<MaxPowerTestResult> MaxPowerTestStand::runMaxPowerTest() {
    try {
        resetEngine();

        PowerRecord maxPower(0.0, 0.0, 0.0, 0.0);
        double previousVelocity = -1.0;
        int iteration = 0;

        while (true) {
            const auto& state = m_engine->getState();
            double currentVelocity = state.rotationSpeed;

            // Обновляем максимальную мощность
            updateMaxPower(maxPower, *m_engine);

            if (shouldStop(currentVelocity, previousVelocity) && iteration > 10) {
                return createSuccessResult(maxPower);
            }

            if (shouldStopByMaxTime(state.time) || shouldStopByMaxIterations(iteration)) {
                return createSuccessResult(maxPower);
            }

            // Выполняем шаг симуляции
            m_engine->update(m_config.timeStep, m_ambientTemperature);
            logCurrentState();

            previousVelocity = currentVelocity;
            iteration++;
        }

    }
    catch (const std::exception& e) {
        return std::make_unique<MaxPowerTestResult>(e.what());
    }
}

bool MaxPowerTestStand::shouldStop(double currentVelocity, double previousVelocity) const {
    if (previousVelocity < 0) {
        return false; // Первая итерация
    }

    double velocityChange = std::abs(currentVelocity - previousVelocity);
    return velocityChange < m_config.velocityEpsilon;
}

void MaxPowerTestStand::updateMaxPower(PowerRecord& currentMax, const Engine& engine) const {
    const auto& state = engine.getState();
    double currentPower = engine.getPower();
    double currentTorque = engine.getTorque(state.rotationSpeed);

    if (currentPower > currentMax.power) {
        currentMax.power = currentPower;
        currentMax.velocity = state.rotationSpeed;
        currentMax.torque = currentTorque;
        currentMax.time = state.time;
    }
}

std::unique_ptr<MaxPowerTestResult> MaxPowerTestStand::createSuccessResult(const PowerRecord& maxPower) const {
    const auto& state = m_engine->getState();
    auto result = std::make_unique<MaxPowerTestResult>(maxPower.power, maxPower.velocity, maxPower.torque, state.rotationSpeed);

    return result;
}