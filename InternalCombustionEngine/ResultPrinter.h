#pragma once

#include "SimulationResult.h"

#include <iostream>

class ResultPrinter {

public:
    static void printOverheatResult(const OverheatTestResult& result);
    static void printMaxPowerResult(const MaxPowerTestResult& result);
    static void printError(const std::string& errorMessage);

    static void printOverheatResult(const std::unique_ptr<OverheatTestResult>& result);
    static void printMaxPowerResult(const std::unique_ptr<MaxPowerTestResult>& result);
    static void printTestResult(const std::unique_ptr<TestResult>& result);

private:
    static void printSectionHeader(const std::string& title);

};

