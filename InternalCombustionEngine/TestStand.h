#pragma once

#include "Engine.h"
#include "SimulationResult.h"
#include "SimulationConfig.h"
#include "SimulationLogger.h"
#include "DefaultEngineConfig.h"

#include <memory>

class TestStand {

protected:
    std::unique_ptr<Engine> m_engine;
    double m_ambientTemperature;
    SimulationConfig m_config;
    SimulationLogger m_logger;

public:
    TestStand(std::unique_ptr<Engine> engine,
        double ambientTemperature,
        const SimulationConfig& config = DefaultEngineConfig::createDefaultSimulationConfig());

    virtual ~TestStand() = default;

    virtual std::unique_ptr<TestResult> run() = 0;

    void enableLogging(bool enable) { m_logger.setEnabled(enable); }
    bool exportLog(const std::string& filename) const { return m_logger.exportToCSV(filename); }

    void setSimulationConfig(const SimulationConfig& config) { m_config = config; }
    const SimulationConfig& getSimulationConfig() const { return m_config; }

protected:
    bool shouldStopByMaxTime(double currentTime) const;
    bool shouldStopByMaxIterations(int iteration) const;
    void logCurrentState();

    void resetEngine();

};

