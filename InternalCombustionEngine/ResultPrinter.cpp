#include "ResultPrinter.h"

#include <iomanip>

void ResultPrinter::printOverheatResult(const OverheatTestResult& result) {
    printSectionHeader("OVERHEAT TEST RESULTS");

    if (!result.success()) {
        std::cout << "(X) TEST FAILED: " << result.errorMessage() << std::endl;
        return;
    }

    std::cout << "(V) Test completed successfully" << std::endl;
    std::cout << "Time to overheat: " << std::fixed << std::setprecision(2)
        << result.timeToOverheat() << " seconds" << std::endl;
    std::cout << "Final temperature: " << result.finalTemperature() << " C" << std::endl;
    std::cout << "Final velocity: " << result.finalVelocity() << " rad/s" << std::endl;
}

void ResultPrinter::printMaxPowerResult(const MaxPowerTestResult& result) {
    printSectionHeader("MAX POWER TEST RESULTS");

    if (!result.success()) {
        std::cout << "(X) TEST FAILED: " << result.errorMessage() << std::endl;
        return;
    }

    std::cout << "(V) Test completed successfully" << std::endl;
    std::cout << "Maximum power: " << std::fixed << std::setprecision(2)
        << result.maxPower() << " kW" << std::endl;
    std::cout << "At velocity: " << result.maxPowerVelocity() << " rad/s" << std::endl;
    std::cout << "Torque at max power: " << result.maxPowerTorque() << " Nm" << std::endl;
    std::cout << "Final velocity: " << result.finalVelocity() << " rad/s" << std::endl;
}

void ResultPrinter::printMaxPowerResult(const std::unique_ptr<MaxPowerTestResult>& result) {
    if (result) {
        printMaxPowerResult(*result);
    }
    else {
        printError("Null result pointer");
    }
}

void ResultPrinter::printTestResult(const std::unique_ptr<TestResult>& result) {
    if (!result) {
        printError("Null result pointer");
        return;
    }

    if (auto overheatResult = dynamic_cast<OverheatTestResult*>(result.get())) {
        printOverheatResult(*overheatResult);
    }
    else if (auto maxPowerResult = dynamic_cast<MaxPowerTestResult*>(result.get())) {
        printMaxPowerResult(*maxPowerResult);
    }
    else {
        printError("Unknown result type");
    }
}

void ResultPrinter::printError(const std::string& errorMessage) {
    std::cout << "ERROR: " << errorMessage << std::endl;
}

void ResultPrinter::printOverheatResult(const std::unique_ptr<OverheatTestResult>& result) {
    if (result) {
        printOverheatResult(*result);
    }
    else {
        printError("Null result pointer");
    }
}

void ResultPrinter::printSectionHeader(const std::string& title) {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "  " << title << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}