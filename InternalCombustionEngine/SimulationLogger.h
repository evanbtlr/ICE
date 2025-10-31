#pragma once

#include "Engine.h"

#include <vector>
#include <string>

/// <summary>
/// Снимок состояния
/// </summary>
struct SimulationSnapshot {
    double time;
    double velocity;
    double temperature;
    double torque;
    double power;

    SimulationSnapshot(double t, double v, double temp, double trq, double pwr)
        : time(t), velocity(v), temperature(temp), torque(trq), power(pwr) {
    }
};

class SimulationLogger {

private:
    std::vector<SimulationSnapshot> m_snapshots;
    bool m_enabled = true;

public:
    void setEnabled(bool enabled) { m_enabled = enabled; }
    bool isEnabled() const { return m_enabled; }

    /// <summary>
    /// Запись снимка состояния
    /// </summary>
    /// <param name="engine">Двигатель</param>
    void logState(const Engine& engine);

    /// <summary>
    /// Очистка лога
    /// </summary>
    void clear() { m_snapshots.clear(); }

    /// <summary>
    /// Экспорт в CSV
    /// </summary>
    /// <param name="filename">Имя файла</param>
    /// <returns></returns>
    bool exportToCSV(const std::string& filename) const;

    /// <summary>
    /// Получение данных
    /// </summary>
    /// <returns>Снимок</returns>
    const std::vector<SimulationSnapshot>& getSnapshots() const { return m_snapshots; }
    size_t getSnapshotCount() const { return m_snapshots.size(); }

};