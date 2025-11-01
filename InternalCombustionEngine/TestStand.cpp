#include "TestStand.h"

#include <stdexcept>

TestStand::TestStand(std::unique_ptr<Engine> engine,
    double ambientTemperature,
    const SimulationConfig& config)
    : m_engine(std::move(engine))
    , m_ambientTemperature(ambientTemperature)
    , m_config(config) {

    if (!m_engine) {
        throw std::invalid_argument("Engine cannot be null");
    }

    if (!m_config.isValid()) {
        throw std::invalid_argument("Invalid simulation configuration");
    }

    resetEngine();
}

bool TestStand::shouldStopByMaxTime(double currentTime) const {
    return currentTime >= m_config.maxSimulationTime;
}

bool TestStand::shouldStopByMaxIterations(int iteration) const {
    return iteration >= m_config.maxIterations;
}

void TestStand::logCurrentState() {
    m_logger.logState(*m_engine);
}

void TestStand::resetEngine() {
    m_engine->reset(m_ambientTemperature);
    m_logger.clear();

    logCurrentState();
}