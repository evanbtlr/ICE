#pragma once

#include "TestStand.h"

class OverheatTestStand : public TestStand {

public:
    using TestStand::TestStand;

    std::unique_ptr<TestResult> run() override;

    std::unique_ptr<OverheatTestResult> runOverheatTest();

private:
    bool shouldStop(const Engine& engine) const;

    std::unique_ptr<OverheatTestResult> createSuccessResult(double simulationTime) const;
    std::unique_ptr<OverheatTestResult> createTimeoutResult() const;

};

