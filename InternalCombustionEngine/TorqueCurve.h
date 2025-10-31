#pragma once

#include <vector>
#include <utility>

class TorqueCurve
{

private:
	std::vector<std::pair<double, double>> m_points;

public:
    TorqueCurve() = default;

    void addPoint(double velocity, double torque);
    double getTorque(double velocity) const;
    double getMaxVelocity() const;
    bool isEmpty() const { return m_points.empty(); }

private:
    void validatePoint(double velocity, double torque) const;
};

