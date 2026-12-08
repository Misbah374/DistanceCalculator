# Distance Calculator

A C++ based distance calculation service designed to support multiple distance algorithms through the **Strategy Design Pattern**.

The project explores extensible software design, separation of responsibilities, input validation, and the application of SOLID principles where appropriate.

## Features

- **N-dimensional Cartesian Distance**
  - Euclidean Distance
  - Manhattan Distance
- **Geographic Distance**
  - Haversine Formula
- Input validation and coordinate compatibility checks.
- Strategy compatibility validation.
- Extensible architecture that allows new distance calculation strategies to be added with minimal changes to existing code.

## Supported Distance Algorithms

| Algorithm | Coordinate System | Description |
|---|---|---|
| Euclidean | Cartesian | Calculates straight-line distance between two N-dimensional points. |
| Manhattan | Cartesian | Calculates the sum of absolute differences across N dimensions. |
| Haversine | Geographic | Calculates the great-circle distance between two geographical coordinates. |

### Units

- Cartesian distance uses the same unit as the input coordinates.
- Haversine distance is returned in kilometres.
- The Haversine implementation uses an Earth radius of **6371 km**.
- Geographic coordinates must be provided as latitude and longitude in degrees.

## Design & Architecture

The project uses the **Strategy Design Pattern** to separate distance calculation algorithms from the calculator itself.

### Core Components

| Component | Responsibility |
|---|---|
| `Point` | Stores coordinates and their coordinate system. Validates individual points. |
| `DistanceStrategy` | Defines the common interface for distance calculation strategies and shared point validation. |
| `EuclideanStrategy` | Implements N-dimensional Euclidean distance. |
| `ManhattanStrategy` | Implements N-dimensional Manhattan distance. |
| `HaversineStrategy` | Implements geographic distance calculation. |
| `DistanceCalculator` | Validates point compatibility, checks strategy compatibility, and delegates the calculation. |
| `CoordinateSystem` | Defines the supported coordinate systems: Cartesian and Geographic. |

### Design Goals

- Separation of responsibilities.
- Extensibility through interchangeable strategies.
- Validation before performing calculations.
- Reduced coupling between the calculator and individual algorithms.
- Application of SOLID principles wherever appropriate.

## How It Works

1. Select a coordinate system.
2. Provide the coordinates for two points.
3. Select a compatible distance algorithm.
4. The calculator validates the inputs and strategy compatibility.
5. The selected strategy performs the calculation and returns the result.

Incompatible coordinate systems, invalid coordinates, and unsupported strategy combinations are rejected with appropriate errors.

## Getting Started

### Prerequisites

- A C++ compiler (GCC or equivalent).
- Support for C++17 or later.

### Compilation

Using GCC:

```bash
g++ -std=c++17 main.cpp -o distance-calculator
```

> Replace `main.cpp` with your source filename if it is different.

### Run

On Linux/macOS:

```bash
./distance-calculator
```

On Windows:

```bash
.\distance-calculator.exe
```

## Future Improvements

The architecture is designed to accommodate additional distance calculation strategies without requiring major changes to the existing calculator logic.

## Learning Outcomes

This project was developed as a practical exercise in:

- Implementing the Strategy Design Pattern.
- Designing extensible and maintainable C++ applications.
- Understanding SOLID principles in practical software design.
- Applying validation and responsibility separation in object-oriented programming.

---
