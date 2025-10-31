#pragma once

#include "EngineState.h"
#include <utility>

class Engine
{

protected:
	EngineState m_state;

public:
    virtual ~Engine() = default;

    virtual double getTorque(double velocity) const = 0;
    virtual double getInertia() const = 0;
    virtual double getOverheatTemperature() const = 0;
    virtual std::pair<double, double> getHeatingCoefficients() const = 0;
    virtual double getCoolingCoefficient() const = 0;

    virtual void update(double dt, double ambientTemperature);

    // Геттеры состояния
    const EngineState& getState() const { return m_state; }
    double getPower() const;

    void setState(const EngineState& state) { m_state = state; }
};

