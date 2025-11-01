#include "SimulationLogger.h"

#include <fstream>
#include <iostream>

void SimulationLogger::logState(const Engine& engine) {
    if (!m_enabled) return;

    const auto& state = engine.getState();
    double torque = engine.getTorque(state.rotationSpeed);
    double power = engine.getPower();

    m_snapshots.emplace_back(state.time, state.rotationSpeed,
        state.temperature, torque, power);
}

bool SimulationLogger::exportToCSV(const std::string& filename) const {
    if (m_snapshots.empty()) {
        return false;
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    // Заголовок CSV
    file << "Time;Velocity;Temperature;Torque;Power;\n";

    // Данные
    for (const auto& snapshot : m_snapshots) {
        file << snapshot.time << ";"
            << snapshot.velocity << ";"
            << snapshot.temperature << ";"
            << snapshot.torque << ";"
            << snapshot.power << ";\n";
    }

    file.close();
    return true;
}