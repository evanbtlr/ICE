# Internal Combustion Engine - Simulation Test Stand

<div align="center">

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)
![Status](https://img.shields.io/badge/Status-Completed-success.svg)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-purple.svg)

**Console application for internal combustion engine simulation and testing**

</div>

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Architecture](#architecture)
- [Simulation Model](#simulation-model)
- [Test Results](#test-results)
- [Project Structure](#project-structure)
- [Development](#development)
- [Contributing](#contributing)
- [License](#license)
- [Acknowledgements](#acknowledgements)

## 🚀 Overview

This project implements a comprehensive test stand for simulating and analyzing the behavior of an internal combustion engine. The application performs two distinct tests to evaluate engine performance:

1. **Overheat Test** - Determines the time required for the engine to reach its overheating temperature
2. **Maximum Power Test** - Finds the engine's peak power output and the corresponding rotational speed

Built with modern C++17 and following object-oriented design principles, the application provides accurate simulation results with configurable precision and detailed logging capabilities.

## ✨ Features

### Core Simulation
- ✅ Realistic physical engine simulation using numerical integration
- ✅ Configurable simulation parameters and precision control
- ✅ Piecewise linear torque curve with linear interpolation
- ✅ Dynamic temperature calculation (heating and cooling)
- ✅ Engine acceleration based on torque and inertia

### Testing Capabilities
- ✅ Two independent test benches with different stop criteria
- ✅ Automatic test termination based on engine conditions
- ✅ Detailed CSV logging of simulation states
- ✅ Configurable simulation time step for accuracy control
- ✅ Protection against infinite loops and timeout handling

### Software Quality
- ✅ Clean, extensible object-oriented architecture
- ✅ Proper memory management with smart pointers
- ✅ Comprehensive error handling and validation
- ✅ User-friendly console interface with input validation
- ✅ Well-documented code with clear separation of concerns
- ✅ Easy to extend with new engine types and test scenarios

## 📋 Requirements

### System Requirements
- **Operating System:** Windows 7/8/10/11 (64-bit)
- **Development Environment:** Microsoft Visual Studio 2019 or newer
- **C++ Standard:** C++17 or higher
- **Memory:** Minimum 4GB RAM
- **Storage:** 50MB free disk space

### Development Dependencies
- Visual Studio C++ Desktop Development workload
- Windows SDK (included with Visual Studio)
- CMake 3.15+ (optional, for alternative builds)

## 🔧 Installation

### Method 1: Using Visual Studio (Recommended)

1. **Clone the repository:**
```bash
git clone https://github.com/evanbtlr/ICE.git
cd ICE
```

2. **Open in Visual Studio:**
   - Open `ICE.sln` file
   - Wait for the solution to load

3. **Build the project:**
   - Select configuration: `Release` or `Debug`
   - Select platform: `x64`
   - Build → Build Solution (Ctrl+Shift+B)

4. **Locate the executable:**
   - Navigate to `bin/Release/ICE.exe` (or `Debug` for debug builds)

### Method 2: Using CMake (Alternative)

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

## 🎮 Usage

### Basic Execution
Run the compiled executable:
```bash
ICE.exe
```

### Interactive Session Example
```
🚗 COMBUSTION ENGINE TEST STAND
================================
Simulating engine behavior and performance...

Enter ambient temperature (°C): 20
✅ Ambient temperature set to: 20°C

Use default simulation parameters? (y/n): y

🔄 Starting overheat test...

==================================================
  OVERHEAT TEST RESULTS
==================================================
✅ Test completed successfully
⏱️  Time to overheat: 115.63 seconds
🌡️  Final temperature: 110.05 °C
⚡ Final velocity: 245.32 rad/s
📊 Log exported to: overheat_test_log.csv

🔄 Starting max power test...

==================================================
  MAX POWER TEST RESULTS
==================================================
✅ Test completed successfully
💪 Maximum power: 21.42 kW
🎯 At velocity: 201.85 rad/s
🔧 Torque at max power: 106.12 N·m
🏁 Final velocity: 299.95 rad/s
📊 Log exported to: max_power_test_log.csv

==================================================
🎉 All tests completed successfully!
Check CSV files for detailed simulation data.
==================================================
```

### Command Line Arguments
While the application is primarily interactive, you can preconfigure it by modifying the source code:
- Default engine parameters in `DefaultEngineConfig.h`
- Simulation settings in `SimulationConfig.h`

### Output Files
The application generates two CSV files:
- `overheat_test_log.csv` - Detailed simulation data for the overheat test
- `max_power_test_log.csv` - Detailed simulation data for the max power test

## 🏗️ Architecture

### Design Patterns Used
- **Strategy Pattern** - Different test implementations with common interface
- **Factory Pattern** - Engine creation with various configurations
- **Observer Pattern** - Simulation state logging
- **Template Method** - Common test infrastructure in base classes

### Core Components

| Component | Purpose | Key Classes |
|-----------|---------|-------------|
| **Engine Core** | Abstract engine model and physics simulation | `Engine`, `EngineState` |
| **Torque Curve** | Piecewise linear torque-velocity relationship | `TorqueCurve` |
| **Test Stands** | Test execution and result collection | `TestStand`, `OverheatTestStand`, `MaxPowerTestStand` |
| **Utilities** | Helper functions and configuration | `EngineFactory`, `ResultPrinter`, `SimulationLogger` |
| **Concrete Engine** | Specific internal combustion engine implementation | `CombustionEngine` |

### Class Relationships
```
┌─────────────────────────────────────────┐
│              Application                │
└────────────────┬────────────────────────┘
                 │
    ┌────────────┴────────────┐
    │                         │
┌───▼─────┐            ┌──────▼──────┐
│Engine   │            │ TestStand   │
│Factory  │            │             │
└───┬─────┘            └──────┬──────┘
    │                         │
    │              ┌──────────┴──────────┐
    │              │                     │
┌───▼──────────────▼─┐           ┌──────▼──────┐
│   CombustionEngine │           │  Overheat   │
│                    │           │  TestStand  │
└───┬────────────────┘           └─────────────┘
    │                                    │
┌───▼────────────────┐           ┌──────▼──────┐
│    Engine (Base)   │           │ MaxPower    │
│                    │           │ TestStand   │
└────────────────────┘           └─────────────┘
```

## 🔬 Simulation Model

### Physical Equations

#### 1. Engine Acceleration
```
a = M / I
Where:
  a = angular acceleration (rad/s²)
  M = torque (N·m) - from torque curve
  I = moment of inertia (kg·m²)
```

#### 2. Heating Rate
```
V_H = M × H_M + V² × H_V
Where:
  V_H = heating rate (°C/s)
  H_M = heating coefficient from torque
  H_V = heating coefficient from rotation
  V = rotational speed (rad/s)
```

#### 3. Cooling Rate
```
V_C = C × (T_ambient - T_engine)
Where:
  V_C = cooling rate (°C/s)
  C = cooling coefficient
  T_ambient = ambient temperature (°C)
  T_engine = engine temperature (°C)
```

#### 4. Engine Power
```
N = M × V / 1000
Where:
  N = power (kW)
  M = torque (N·m)
  V = rotational speed (rad/s)
```

### Numerical Integration
The simulation uses the Euler method with configurable time step (`dt`):
```
V(t + dt) = V(t) + a(t) × dt
T(t + dt) = T(t) + [V_H(t) + V_C(t)] × dt
```

## 📊 Test Results

### Overheat Test
**Purpose:** Determine how long the engine runs before reaching overheating temperature.

**Stop Condition:**
```
T_engine >= T_overheat
Where T_overheat = 110°C (default)
```

**Output:**
- Time to overheat (seconds)
- Final temperature and velocity
- CSV log with time-series data

### Maximum Power Test
**Purpose:** Find the maximum power output and corresponding rotational speed.

**Stop Condition:**
```
|V(t) - V(t - dt)| < epsilon
Where epsilon = 0.001 rad/s (configurable)
```

**Output:**
- Maximum power (kW)
- Rotational speed at max power (rad/s)
- Torque at max power (N·m)
- Final rotational speed
- CSV log with time-series data

## 📁 Project Structure

```
EngineSimulation/
├── .gitignore                          # Git ignore patterns
├── README.md                           # This documentation
├── ICE.sln                             # Visual Studio solution
├── CMakeLists.txt                      # CMake build configuration
│
├── include/                            # Header files
│   ├── core/                           # Core simulation classes
│   │   ├── Engine.h
│   │   ├── EngineState.h
│   │   ├── TorqueCurve.h
│   │   └── SimulationResult.h
│   │
│   ├── engines/                        # Engine implementations
│   │   └── CombustionEngine.h
│   │
│   ├── tests/                          # Test bench implementations
│   │   ├── TestStand.h
│   │   ├── OverheatTestStand.h
│   │   └── MaxPowerTestStand.h
│   │
│   ├── utils/                          # Utility classes
│   │   ├── EngineFactory.h
│   │   ├── ResultPrinter.h
│   │   ├── SimulationLogger.h
│   │   ├── SimulationConfig.h
│   │   └── DefaultEngineConfig.h
│   │
│   └── Application.h
│
├── src/                                # Source files
│   ├── core/                           # Core implementation
│   │   ├── Engine.cpp
│   │   └── TorqueCurve.cpp
│   │
│   ├── engines/                        # Engine implementation
│   │   └── CombustionEngine.cpp
│   │
│   ├── tests/                          # Test bench implementation
│   │   ├── TestStand.cpp
│   │   ├── OverheatTestStand.cpp
│   │   └── MaxPowerTestStand.cpp
│   │
│   ├── utils/                          # Utility implementation
│   │   ├── EngineFactory.cpp
│   │   ├── ResultPrinter.cpp
│   │   ├── SimulationLogger.cpp
│   │   └── DefaultEngineConfig.cpp
│   │
│   ├── Application.cpp        
│   └── InternalCombustionEngine.cpp    # Application entry point
│
├── bin/                                # Compiled binaries
│   ├── Debug/                          # Debug builds
│   └── Release/                        # Release builds
│
└── docs/                               # Additional documentation
    ├── images/                         # Documentation images
    └── design/                         # Design documents
```

## 💻 Development

### Building from Source

1. **Prerequisites:**
   - Visual Studio 2019+ with C++ support
   - Git for version control

2. **Setup Development Environment:**
```bash
# Clone repository
git clone https://github.com/evanbtlr/ICE.git

# Open in Visual Studio
start ICE.sln
```

3. **Build Configuration:**
   - **Debug:** Includes debug symbols, assertions, and logging
   - **Release:** Optimized for performance, minimal logging

### Code Style Guidelines

- **Naming Convention:**
  - Classes: `PascalCase`
  - Methods: `camelCase`
  - Variables: `camelCase`
  - Member variables: `m_camelCase`
  - Constants: `UPPER_SNAKE_CASE`

- **File Organization:**
  - One class per header/source pair
  - Headers in `include/`, sources in `src/`
  - Group related classes in directories

- **Documentation:**
  - Document public interfaces with Doxygen-style comments
  - Include parameter descriptions and return values
  - Document complex algorithms

### Adding New Features

#### Adding a New Engine Type
1. Create new engine class inheriting from `Engine`
2. Implement all pure virtual methods
3. Add factory method in `EngineFactory`
4. Test with existing test benches

#### Adding a New Test
1. Create new test class inheriting from `TestStand`
2. Implement `run()` method with specific stop conditions
3. Define result structure inheriting from `TestResult`
4. Add result printing support in `ResultPrinter`

### Debugging Tips
- Use `SimulationLogger` to track engine state over time
- Export logs to CSV for analysis in external tools
- Adjust time step (`dt`) for better precision
- Monitor iteration counts to detect infinite loops

## 🤝 Contributing

Contributions are welcome! Here's how you can help:

### Reporting Issues
1. Check existing issues to avoid duplicates
2. Provide detailed reproduction steps
3. Include system information and error logs
4. Specify expected vs actual behavior

### Submitting Changes
1. Fork the repository
2. Create a feature branch: `git checkout -b feature/amazing-feature`
3. Commit your changes: `git commit -m 'Add amazing feature'`
4. Push to the branch: `git push origin feature/amazing-feature`
5. Open a Pull Request

### Development Workflow
1. Discuss major changes via issues first
2. Follow existing code style and patterns
3. Write clear commit messages
4. Update documentation as needed
5. Test changes thoroughly

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2024 Engine Simulation Project

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 🙏 Acknowledgements

- **Original Task** - Provided by Forward Company for C++ developer assessment
- **Physics Model** - Based on internal combustion engine thermodynamics
- **Development Tools** - Microsoft Visual Studio Community Edition
- **Inspiration** - Real-world engine test benches and simulation software

### References
1. Internal Combustion Engine Fundamentals by John B. Heywood
2. Engineering Thermodynamics by P.K. Nag
3. Numerical Methods for Engineers by Steven C. Chapra

---

<div align="center">

**Built with precision and passion for engineering simulation**

*"Simulation is experimentation with mathematical models instead of physical systems"*

</div>