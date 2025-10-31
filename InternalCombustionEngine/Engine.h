#pragma once

#include "EngineState.h"
#include "SimulationResult.h"

#include <utility>

class Engine {

protected:
	EngineState m_state;

public:
    virtual ~Engine() = default;

    virtual double getTorque(double velocity) const = 0;
    virtual double getInertia() const = 0;
    virtual double getOverheatTemperature() const = 0;
    virtual std::pair<double, double> getHeatingCoefficients() const = 0;
    virtual double getCoolingCoefficient() const = 0;

    /// <summary>
    /// Основной метод обновления состояния двигателя за время dt
    /// </summary>
    /// <param name="dt">DT</param>
    /// <param name="ambientTemperature">Температура окружающей среды</param>
    virtual void update(double dt, double ambientTemperature);

    const EngineState& getState() const { return m_state; }
    double getPower() const;

    void setState(const EngineState& state) { m_state = state; }
    void reset(double ambientTemperature);

    bool isOverheated() const;
    double calculateHeatingRate() const;
    double calculateCoolingRate(double ambientTemperature) const;

protected:
    virtual double calculateAcceleration() const;
    virtual double calculateTemperatureChange(double ambientTemperature) const;

};

