#include "TorqueCurve.h"

#include <stdexcept>
#include <algorithm>

void TorqueCurve::addPoint(double velocity, double torque) {
    validatePoint(velocity, torque);
    m_points.emplace_back(velocity, torque);

    // —ортируем точки по скорости дл€ быстрого поиска
    std::sort(m_points.begin(), m_points.end(),
        [](const auto& a, const auto& b) { return a.first < b.first; });
}

double TorqueCurve::getTorque(double velocity) const {
    if (m_points.empty()) {
        throw std::runtime_error("Torque curve is empty");
    }

    // TODO: –еализовать линейную интерпол€цию
    
    // ¬ременна€ заглушка - возвращаем первый момент
    return m_points.front().second;
}

double TorqueCurve::getMaxVelocity() const {
    if (m_points.empty()) return 0.0;
    return m_points.back().first;
}

void TorqueCurve::validatePoint(double velocity, double torque) const {
    if (velocity < 0) {
        throw std::invalid_argument("Velocity cannot be negative");
    }

    // ...
}