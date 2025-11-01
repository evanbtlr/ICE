#pragma once

#include "Engine.h"
#include "TorqueCurve.h"

class CombustionEngine : public Engine {

private:
    double m_inertia;
    double m_overheatTemp;
    double m_heatingCoeffTorque;
    double m_heatingCoeffRotation;
    double m_coolingCoeff;

    TorqueCurve m_torqueCurve;

public:
    CombustionEngine(double initialTemperature,
        double inertia,
        double overheatTemp,
        double heatingCoeffTorque,
        double heatingCoeffRotation,
        double coolingCoeff,
        const TorqueCurve& torqueCurve);

    // Запрещаем копирование и присваивание
    CombustionEngine(const CombustionEngine&) = delete;
    CombustionEngine& operator=(const CombustionEngine&) = delete;

    // Разрешаем перемещение
    CombustionEngine(CombustionEngine&&) = default;
    CombustionEngine& operator=(CombustionEngine&&) = default;

    double getTorque(double velocity) const override;
    double getInertia() const override;
    double getOverheatTemperature() const override;
    std::pair<double, double> getHeatingCoefficients() const override;
    double getCoolingCoefficient() const override;

    bool validateParameters() const;

    const TorqueCurve& getTorqueCurve() const { return m_torqueCurve; }

private:
    void initialize(double initialTemperature);

};

