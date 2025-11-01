#include "TorqueCurve.h"

#include <stdexcept>
#include <algorithm>
#include <cmath>

void TorqueCurve::addPoint(double velocity, double torque) {
    validatePoint(velocity, torque);

    // ѕровер€ем, нет ли уже точки с такой скоростью
    auto it = std::find_if(m_points.begin(), m_points.end(),
        [velocity](const auto& point) {
            return std::abs(point.first - velocity) < 1e-9;
        });

    if (it != m_points.end()) {
        it->second = torque; // ќбновл€ем существующую точку
    }
    else {
        m_points.emplace_back(velocity, torque);
    }

    // —ортируем точки по скорости дл€ корректной интерпол€ции
    std::sort(m_points.begin(), m_points.end(),
        [](const auto& a, const auto& b) {
            return a.first < b.first;
        });
}

double TorqueCurve::getTorque(double velocity) const {
    ensureNotEmpty();

    if (velocity <= m_points.front().first) {
        return m_points.front().second;
    }

    if (velocity >= m_points.back().first) {
        return m_points.back().second;
    }

    // Ћинейна€ интерпол€ци€ между точками
    auto points = findNearestPoints(velocity);
    const auto& left_point = m_points[points.left];
    const auto& right_point = m_points[points.right];

    //  оэффициент интерпол€ции
    double t = (velocity - left_point.first) / (right_point.first - left_point.first);

    // Ћинейна€ интерпол€ци€ момента
    return left_point.second + t * (right_point.second - left_point.second);
}

double TorqueCurve::getMaxVelocity() const {
    ensureNotEmpty();

    return m_points.back().first;
}

TorqueCurve::NearestPoints TorqueCurve::findNearestPoints(double velocity) const {
    ensureNotEmpty();

    // »щем первую точку, где скорость >= заданной
    auto it = std::lower_bound(m_points.begin(), m_points.end(), velocity,
        [](const auto& point, double v) { return point.first < v; });

    if (it == m_points.begin()) {
        return { 0, 1 };
    }
    if (it == m_points.end()) {
        return { m_points.size() - 2, m_points.size() - 1 };
    }

    size_t right_idx = std::distance(m_points.begin(), it);
    size_t left_idx = right_idx - 1;

    return NearestPoints(left_idx, right_idx);
}

void TorqueCurve::validatePoint(double velocity, double torque) const {
    if (velocity < 0) {
        throw std::invalid_argument("Velocity cannot be negative");
    }

    if (std::isnan(velocity) || std::isnan(torque)) {
        throw std::invalid_argument("Velocity and torque cannot be NaN");
    }

    if (std::isinf(velocity) || std::isinf(torque)) {
        throw std::invalid_argument("Velocity and torque cannot be infinite");
    }
}

void TorqueCurve::ensureNotEmpty() const {
    if (m_points.empty()) {
        throw std::runtime_error("Torque curve is empty");
    }
}