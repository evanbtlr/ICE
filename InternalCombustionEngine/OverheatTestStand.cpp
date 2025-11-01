#include "OverheatTestStand.h"

std::unique_ptr<TestResult> OverheatTestStand::run() {
    return runOverheatTest();
}

std::unique_ptr<OverheatTestResult> OverheatTestStand::runOverheatTest() {
    try {
        resetEngine();

        int iteration = 0;
        double currentTime = 0.0;

        while (true) {
            if (shouldStop(*m_engine)) {
                return createSuccessResult(currentTime);
            }

            if (shouldStopByMaxTime(currentTime) || shouldStopByMaxIterations(iteration)) {
                return createTimeoutResult();
            }

            // Выполняем шаг симуляции
            m_engine->update(m_config.timeStep, m_ambientTemperature);
            logCurrentState();

            currentTime = m_engine->getState().time;
            iteration++;
        }

    }
    catch (const std::exception& e) {
        return std::make_unique<OverheatTestResult>(e.what());
    }
}

bool OverheatTestStand::shouldStop(const Engine& engine) const {
    return engine.isOverheated();
}

std::unique_ptr<OverheatTestResult> OverheatTestStand::createSuccessResult(double simulationTime) const {
    const auto& state = m_engine->getState();
    return std::make_unique<OverheatTestResult>(simulationTime, state.temperature, state.rotationSpeed);
}

std::unique_ptr<OverheatTestResult> OverheatTestStand::createTimeoutResult() const {
    const auto& state = m_engine->getState();
    auto result = std::make_unique<OverheatTestResult>("Simulation timeout - engine did not overheat within limits");

    return result;
}