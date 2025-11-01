#pragma once

#include <vector>
#include <utility>



class TorqueCurve {

private:
	std::vector<std::pair<double, double>> m_points; // <V, M>

public:
    TorqueCurve() = default;

    /// <summary>
    /// Добавление точки в характеристику
    /// </summary>
    /// <param name="velocity">Скорость</param>
    /// <param name="torque">Крутящий момент</param>
    void addPoint(double velocity, double torque);

    /// <summary>
    /// Получение момента для заданной скорости (с линейной интерполяцией)
    /// </summary>
    /// <param name="velocity">Скорость</param>
    /// <returns>Крутящий момент</returns>
    double getTorque(double velocity) const;


    double getMaxVelocity() const;
    bool isEmpty() const { return m_points.empty(); }
    size_t size() const { return m_points.size(); }

public:
    struct NearestPoints {
        size_t left;
        size_t right;

        NearestPoints() = default;

        NearestPoints(size_t l, size_t r)
            : left(l), right(r) {
        }
    };

    /// <summary>
    /// Поиск соседних точек для интерполяции
    /// </summary>
    /// <param name="velocity">Скорость</param>
    /// <returns>Ближайшие точки</returns>
    NearestPoints findNearestPoints(double velocity) const;

private:
    void validatePoint(double velocity, double torque) const;
    void ensureNotEmpty() const;
};

