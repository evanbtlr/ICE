#pragma once
#include "TestStand.h"

class MaxPowerTestStand : public TestStand {
public:
    using TestStand::TestStand;

    std::unique_ptr<TestResult> run() override;

    std::unique_ptr<MaxPowerTestResult> runMaxPowerTest();

private:
    struct PowerRecord {
        double power;
        double velocity;
        double torque;
        double time;

        PowerRecord(double p, double v, double t, double tm)
            : power(p), velocity(v), torque(t), time(tm) {
        }
    };

    bool shouldStop(double currentVelocity, double previousVelocity) const;
    void updateMaxPower(PowerRecord& currentMax, const Engine& engine) const;
    std::unique_ptr<MaxPowerTestResult> createSuccessResult(const PowerRecord& maxPower) const;
};

