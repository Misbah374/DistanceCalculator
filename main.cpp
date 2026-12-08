#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <memory>
#include <map>
#include <algorithm>
#include <utility>

using namespace std;

// ==========================================
// 1. COORDINATE SYSTEM
// ==========================================

enum class CoordinateSystem {
    CARTESIAN,
    GEOGRAPHIC
};

// ==========================================
// 2. POINT CLASS
// ==========================================

class Point {
private:
    vector<double> coordinates;
    CoordinateSystem coordinateSystem;

public:
    Point(vector<double> coordinates, CoordinateSystem system): coordinates(move(coordinates)), coordinateSystem(system) {
        validate();
    }

    const vector<double>& getCoordinates() const {
        return coordinates;
    }

    CoordinateSystem getCoordinateSystem() const {
        return coordinateSystem;
    }

    void validate() const {
        if (coordinates.empty()) {
            throw invalid_argument(
                "Coordinates cannot be empty"
            );
        }

        for (double value : coordinates) {
            if (!isfinite(value)) {
                throw invalid_argument("Coordinates must be finite");
            }
        }

        if (coordinateSystem == CoordinateSystem::GEOGRAPHIC) {
            if (coordinates.size() != 2) {
                throw invalid_argument("Geographic point requires exactly 2 coordinates");
            }
            double latitude = coordinates[0];
            double longitude = coordinates[1];
            if (latitude < -90 || latitude > 90) {
                throw invalid_argument("Invalid latitude");
            }
            if (longitude < -180 || longitude > 180) {
                throw invalid_argument("Invalid longitude");
            }
        }
        else if (coordinateSystem != CoordinateSystem::CARTESIAN) {
            throw invalid_argument("Unknown coordinate system");
        }
    }
};

// ==========================================
// 3. DISTANCE STRATEGY INTERFACE
// ==========================================

class DistanceStrategy {
public:
    // Common validation for all strategies
    static void validatePoints(const Point& a, const Point& b) {
        if (a.getCoordinateSystem() != b.getCoordinateSystem()) {
            throw invalid_argument("Both points must use the same coordinate system");
        }
        if (a.getCoordinates().size() != b.getCoordinates().size()) {
            throw invalid_argument("Both points must have the same dimensions");
        }
    }
    virtual double calculate(const Point& pointA, const Point& pointB) const = 0;
    virtual bool supports(CoordinateSystem system) const = 0;
    virtual ~DistanceStrategy() = default;
};

// ==========================================
// 4. EUCLIDEAN STRATEGY
// ==========================================

class EuclideanStrategy : public DistanceStrategy {
public:
    double calculate(
        const Point& pointA,
        const Point& pointB
    ) const override {
        validatePoints(pointA, pointB);
        if (!supports(pointA.getCoordinateSystem())) {
            throw invalid_argument("Euclidean strategy requires Cartesian points");
        }
        const auto& a = pointA.getCoordinates();
        const auto& b = pointB.getCoordinates();
        double distance = 0.0;
        for (size_t i = 0; i < a.size(); i++) {
            double difference = a[i] - b[i];
            distance = hypot(distance, difference);
        }
        if (!isfinite(distance)) {
            throw overflow_error("Euclidean distance overflow");
        }
        return distance;
    }
    bool supports(CoordinateSystem system) const override {
        return system == CoordinateSystem::CARTESIAN;
    }
};

// ==========================================
// 5. MANHATTAN STRATEGY
// ==========================================

class ManhattanStrategy : public DistanceStrategy {
public:
    double calculate(const Point& pointA, const Point& pointB) const override {
        validatePoints(pointA, pointB);
        if (!supports(pointA.getCoordinateSystem())) {
            throw invalid_argument("Manhattan strategy requires Cartesian points");
        }
        const auto& a = pointA.getCoordinates();
        const auto& b = pointB.getCoordinates();
        double distance = 0.0;
        for (size_t i = 0; i < a.size(); i++) {
            distance += abs(a[i] - b[i]);
            if (!isfinite(distance)) {
                throw overflow_error("Manhattan distance overflow");
            }
        }
        return distance;
    }
    bool supports(CoordinateSystem system) const override {
        return system == CoordinateSystem::CARTESIAN;
    }
};

// ==========================================
// 6. HAVERSINE STRATEGY
// ==========================================

class HaversineStrategy : public DistanceStrategy {
private:
    static constexpr double EARTH_RADIUS_KM = 6371.0;
    static constexpr double PI = 3.14159265358979323846;
    double toRadians(double degree) const {
        return degree * PI / 180.0;
    }

public:
    double calculate(const Point& pointA, const Point& pointB) const override {
        validatePoints(pointA, pointB);
        if (!supports(pointA.getCoordinateSystem())) {
            throw invalid_argument("Haversine strategy requires geographic points");
        }
        const auto& a = pointA.getCoordinates();
        const auto& b = pointB.getCoordinates();

        double lat1 = toRadians(a[0]);
        double lon1 = toRadians(a[1]);
        double lat2 = toRadians(b[0]);
        double lon2 = toRadians(b[1]);

        double deltaLat = lat2 - lat1;
        double deltaLon = lon2 - lon1;

        double h = pow(sin(deltaLat / 2), 2) + cos(lat1) * cos(lat2) *pow(sin(deltaLon / 2), 2);

        // Protect against floating-point rounding errors.
        h = max(0.0, min(1.0, h));

        double centralAngle =2 * atan2(sqrt(h), sqrt(1.0 - h));
        return EARTH_RADIUS_KM * centralAngle;
    }

    bool supports(CoordinateSystem system) const override {
        return system == CoordinateSystem::GEOGRAPHIC;
    }
};

// ==========================================
// 8. DISTANCE CALCULATOR
// ==========================================

class DistanceCalculator {
private:
    void validatePoints(const Point& a, const Point& b) const {
        DistanceStrategy::validatePoints(a, b);
    }

public:
    double calculate(
        const Point& pointA,
        const Point& pointB,
        const DistanceStrategy& strategy
    ) const {

        // Validate points
        validatePoints(pointA, pointB);

        // Validate strategy compatibility
        if (!strategy.supports(pointA.getCoordinateSystem())) {
            throw invalid_argument(
                "Selected strategy is incompatible with these points"
            );
        }

        // Delegate calculation
        return strategy.calculate(pointA, pointB);
    }
};

// ==========================================
// 9. MAIN
// ==========================================


int main() {
    try {
        // 1. Create strategies
        EuclideanStrategy euclidean;
        ManhattanStrategy manhattan;
        HaversineStrategy haversine;

        // 2. Create calculator
        DistanceCalculator calculator;

        cout << "==============================\n";
        cout << "     DISTANCE CALCULATOR\n";
        cout << "==============================\n";

        // 3. Coordinate system selection
        int systemChoice;

        cout << "\nSelect coordinate system:\n";
        cout << "1. Cartesian\n";
        cout << "2. Geographic\n";
        cout << "Choice: ";

        if (!(cin >> systemChoice) ||
            (systemChoice != 1 && systemChoice != 2)) {
            throw invalid_argument("Invalid coordinate system choice");
        }

        CoordinateSystem system =
            (systemChoice == 1)
            ? CoordinateSystem::CARTESIAN
            : CoordinateSystem::GEOGRAPHIC;

        // 4. Select dimensions
        int dimensions = 2;

        if (system == CoordinateSystem::CARTESIAN) {
            cout << "\nEnter number of dimensions: ";

            if (!(cin >> dimensions) || dimensions <= 0) {
                throw invalid_argument("Invalid dimension count");
            }
        }

        // 5. Input first point
        vector<double> coordinatesA(dimensions);

        cout << "\nEnter coordinates of Point A:\n";

        for (int i = 0; i < dimensions; i++) {
            cout << "Coordinate " << i + 1 << ": ";

            if (!(cin >> coordinatesA[i])) {
                throw invalid_argument("Invalid coordinate input");
            }
        }

        // 6. Input second point
        vector<double> coordinatesB(dimensions);

        cout << "\nEnter coordinates of Point B:\n";

        for (int i = 0; i < dimensions; i++) {
            cout << "Coordinate " << i + 1 << ": ";

            if (!(cin >> coordinatesB[i])) {
                throw invalid_argument("Invalid coordinate input");
            }
        }

        // 7. Create Point objects
        Point pointA(coordinatesA, system);
        Point pointB(coordinatesB, system);

        // 8. Algorithm selection
        int algorithmChoice;

        cout << "\nSelect distance algorithm:\n";

        if (system == CoordinateSystem::CARTESIAN) {
            cout << "1. Euclidean\n";
            cout << "2. Manhattan\n";
        }
        else {
            cout << "1. Haversine\n";
        }

        cout << "Choice: ";

        if (!(cin >> algorithmChoice)) {
            throw invalid_argument("Invalid algorithm choice");
        }

        // 9. Calculate distance
        double result;

        if (system == CoordinateSystem::CARTESIAN) {

            switch (algorithmChoice) {
                case 1:
                    result = calculator.calculate(
                        pointA, pointB, euclidean
                    );
                    break;

                case 2:
                    result = calculator.calculate(
                        pointA, pointB, manhattan
                    );
                    break;

                default:
                    throw invalid_argument("Invalid algorithm choice");
            }

        }
        else {

            switch (algorithmChoice) {
                case 1:
                    result = calculator.calculate(
                        pointA, pointB, haversine
                    );
                    break;

                default:
                    throw invalid_argument("Invalid algorithm choice");
            }
        }

        // 10. Display result
        cout << "\n==============================\n";
        cout << "Distance: " << result;

        if (system == CoordinateSystem::GEOGRAPHIC) {
            cout << " km";
        }

        cout << "\n==============================\n";

    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << '\n';
    }

    return 0;
}
