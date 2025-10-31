// InternalCombustionEngine.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>

#include "Engine.h"

double readAmbientTemperature() {
    double temperature;
    std::cout << "Enter ambient temperature (C): ";
    std::cin >> temperature;

    if (!std::cin) {
        throw std::runtime_error("Invalid temperature input");
    }

    return temperature;
}

int main()
{
    try {
        std::cout << "Internal Combustion Engine Test Stand" << std::endl;
        std::cout << "=====================================" << std::endl;

        double ambientTemp = readAmbientTemperature();
        std::cout << "Ambient temperature set to: " << ambientTemp << " C" << std::endl;

        // TODO: Создать двигатель и запустить тесты

        std::cout << "Simulation completed successfully!" << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Unknown error occurred" << std::endl;
        return 1;
    }

    return 0;
}

