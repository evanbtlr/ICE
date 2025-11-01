#include "Application.h"

#include "DefaultEngineConfig.h"

#include <iostream>
#include "EngineFactory.h"
#include "OverheatTestStand.h"
#include "ResultPrinter.h"
#include "MaxPowerTestStand.h"


void Application::run()
{
    printWelcome();
    readAmbientTemperature();
    configureSimulation();
    runTests();
    printGoodbye();
}

void Application::printWelcome()
{
    std::cout << "INTERNAL COMBUSTION ENGINE TEST STAND" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "Simulating engine behavior and performance..." << std::endl;
}

void Application::readAmbientTemperature()
{
    while (true) {
        std::cout << "\nEnter ambient temperature (C): ";
        std::cin >> m_ambientTemperature;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "(X) Invalid input. Please enter a valid number." << std::endl;
        }
        else if (m_ambientTemperature < -100 || m_ambientTemperature > 100) {
            std::cout << "(X) Temperature must be between -100°C and 100°C." << std::endl;
        }
        else {
            break;
        }
    }

    std::cout << "(V) Ambient temperature set to: " << m_ambientTemperature << " C" << std::endl;
}

void Application::configureSimulation()
{
    m_config = DefaultEngineConfig::createDefaultSimulationConfig();

    char choice;
    std::cout << "\nUse default simulation parameters? (y/n): ";
    std::cin >> choice;

    if (choice == 'n' || choice == 'N') {
        configureCustomParameters();
    }
}

void Application::configureCustomParameters()
{
    std::cout << "\n--- Custom Simulation Configuration ---" << std::endl;

    std::cout << "Time step (default " << m_config.timeStep << " s): ";
    std::cin >> m_config.timeStep;

    std::cout << "Max simulation time (default " << m_config.maxSimulationTime << " s): ";
    std::cin >> m_config.maxSimulationTime;

    if (!m_config.isValid()) {
        std::cout << "Invalid parameters, using defaults." << std::endl;
        m_config = DefaultEngineConfig::createDefaultSimulationConfig();
    }
}

void Application::runTests()
{
    // Тест на перегрев
    runOverheatTest();

    // Тест на максимальную мощность
    runMaxPowerTest();
}

void Application::runOverheatTest()
{
    std::cout << "\n- Starting overheat test..." << std::endl;

    auto engine = EngineFactory::createDefaultEngine(m_ambientTemperature);
    OverheatTestStand testStand(std::move(engine), m_ambientTemperature, m_config);
    testStand.enableLogging(true);

    auto result = testStand.run();
    ResultPrinter::printTestResult(result);

    testStand.exportLog("overheat_test_log.csv");
    std::cout << "Log exported to: overheat_test_log.csv" << std::endl;
}

void Application::runMaxPowerTest()
{
    std::cout << "\n- Starting max power test..." << std::endl;

    auto engine = EngineFactory::createDefaultEngine(m_ambientTemperature);
    MaxPowerTestStand testStand(std::move(engine), m_ambientTemperature, m_config);
    testStand.enableLogging(true);

    auto result = testStand.run();
    ResultPrinter::printTestResult(result);

    testStand.exportLog("max_power_test_log.csv");
    std::cout << "Log exported to: max_power_test_log.csv" << std::endl;
}

void Application::printGoodbye()
{
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "All tests completed successfully!" << std::endl;
    std::cout << "Check CSV files for detailed simulation data." << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}