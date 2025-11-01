#pragma once
#include "SimulationConfig.h"
#include <memory>
#include "Engine.h"

class Application {
private:
    double m_ambientTemperature;
    SimulationConfig m_config;

public:
    void run();

private:
    void printWelcome();
    void readAmbientTemperature();
    void configureSimulation();
    void configureCustomParameters();
    void runTests();
    void runOverheatTest();
    void runMaxPowerTest();
    void printGoodbye();

};

