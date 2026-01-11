// simulation.cpp
// Implementation of physics simulations for the physics simulator

#include "simulation.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>

// Reads a floating point value from the user with basic error checking.
double readDouble(const std::string &prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            // Invalid input: clear the error and discard the rest of the line
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод. Пожалуйста, введите число.\n";
        } else {
            return value;
        }
    }
}

// Reads a strictly positive floating point value from the user.
double readPositiveDouble(const std::string &prompt) {
    double value;
    do {
        value = readDouble(prompt);
        if (value <= 0.0) {
            std::cout << "Значение должно быть положительным. Попробуйте ещё раз.\n";
        }
    } while (value <= 0.0);
    return value;
}

// Helper to initialize SimulationData with reserved capacity
static SimulationData initSimulationData(size_t steps, bool twoDimensional = false) {
    SimulationData data;
    data.time.reserve(steps);
    data.position.reserve(steps);
    data.velocity.reserve(steps);
    if (twoDimensional) {
        data.xPosition.reserve(steps);
        data.xVelocity.reserve(steps);
    }
    return data;
}

SimulationData simulateFallingBody() {
    std::cout << "\n=== Симуляция падения тела с сопротивлением воздуха (линейная модель) ===\n";
    double mass = readPositiveDouble("Введите массу тела (кг): ");
    double k = readPositiveDouble("Введите коэффициент сопротивления (кг/с): ");
    double height = readPositiveDouble("Введите начальную высоту (м): ");
    double v0 = readDouble("Введите начальную скорость (м/с, положительная — вниз): ");
    double dt = readPositiveDouble("Введите шаг по времени (с): ");
    double totalTime = readPositiveDouble("Введите общее время моделирования (с): ");

    size_t steps = static_cast<size_t>(totalTime / dt) + 1;
    SimulationData data = initSimulationData(steps);

    double g = 9.81; // acceleration due to gravity (m/s^2)
    double t = 0.0;
    double v = v0;
    double s = height;
    for (size_t i = 0; i < steps && s >= 0.0; ++i) {
        data.time.push_back(t);
        data.position.push_back(s);
        data.velocity.push_back(v);
        // Compute acceleration with linear drag (positive downward direction)
        double a = g - (k / mass) * v;
        // Update velocity
        v += a * dt;
        // Update remaining height: subtract the distance travelled downward
        s -= v * dt;
        t += dt;
    }
    return data;
}

SimulationData simulateSpring() {
    std::cout << "\n=== Симуляция колебаний пружины (простая гармоника) ===\n";
    double mass = readPositiveDouble("Введите массу груза (кг): ");
    double springConstant = readPositiveDouble("Введите жёсткость пружины k (Н/м): ");
    double x0 = readDouble("Введите начальное смещение x0 (м): ");
    double v0 = readDouble("Введите начальную скорость v0 (м/с): ");
    double dt = readPositiveDouble("Введите шаг по времени (с): ");
    double totalTime = readPositiveDouble("Введите общее время моделирования (с): ");

    size_t steps = static_cast<size_t>(totalTime / dt) + 1;
    SimulationData data = initSimulationData(steps);

    double t = 0.0;
    double x = x0;
    double v = v0;
    for (size_t i = 0; i < steps; ++i) {
        data.time.push_back(t);
        data.position.push_back(x);
        data.velocity.push_back(v);
        // acceleration from Hooke's law: a = -(k/m)*x
        double a = -(springConstant / mass) * x;
        // Euler integration
        v += a * dt;
        x += v * dt;
        t += dt;
    }
    return data;
}

SimulationData simulateConstantAcceleration() {
    std::cout << "\n=== Симуляция движения с постоянным ускорением ===\n";
    double s0 = readDouble("Введите начальное положение s0 (м): ");
    double v0 = readDouble("Введите начальную скорость v0 (м/с): ");
    double a = readDouble("Введите ускорение a (м/с^2): ");
    double dt = readPositiveDouble("Введите шаг по времени (с): ");
    double totalTime = readPositiveDouble("Введите общее время моделирования (с): ");

    size_t steps = static_cast<size_t>(totalTime / dt) + 1;
    SimulationData data = initSimulationData(steps);

    double t = 0.0;
    double s = s0;
    double v = v0;
    for (size_t i = 0; i < steps; ++i) {
        data.time.push_back(t);
        data.position.push_back(s);
        data.velocity.push_back(v);
        // update
        v += a * dt;
        s += v * dt;
        t += dt;
    }
    return data;
}

SimulationData simulateChargedParticle() {
    std::cout << "\n=== Симуляция движения заряда в однородном электрическом поле ===\n";
    double mass = readPositiveDouble("Введите массу частицы (кг): ");
    double charge = readDouble("Введите заряд частицы q (Кл, положительный или отрицательный): ");
    double field = readDouble("Введите напряженность электрического поля E (В/м): ");
    double vx0 = readDouble("Введите начальную скорость по оси X (м/с): ");
    double vy0 = readDouble("Введите начальную скорость по оси Y (м/с): ");
    double dt = readPositiveDouble("Введите шаг по времени (с): ");
    double totalTime = readPositiveDouble("Введите общее время моделирования (с): ");

    size_t steps = static_cast<size_t>(totalTime / dt) + 1;
    SimulationData data = initSimulationData(steps, true);

    double t = 0.0;
    double x = 0.0;
    double y = 0.0;
    double vx = vx0;
    double vy = vy0;
    // constant acceleration in y: a_y = qE/m; x acceleration assumed zero
    double ay = (charge * field) / mass;
    double ax = 0.0;
    for (size_t i = 0; i < steps; ++i) {
        data.time.push_back(t);
        data.xPosition.push_back(x);
        data.position.push_back(y);
        data.xVelocity.push_back(vx);
        data.velocity.push_back(vy);
        // update velocities
        vx += ax * dt;
        vy += ay * dt;
        // update positions
        x += vx * dt;
        y += vy * dt;
        t += dt;
    }
    return data;
}

void displayResults(const SimulationData &data) {
    // Determine if we have 2D data
    bool twoD = !data.xPosition.empty();
    std::cout << std::fixed << std::setprecision(3);
    if (twoD) {
        std::cout << "t(s)\t x(m)\t y(m)\t vx(m/s)\t vy(m/s)\n";
        for (size_t i = 0; i < data.time.size(); ++i) {
            std::cout << data.time[i] << "\t" << data.xPosition[i] << "\t" << data.position[i]
                      << "\t" << data.xVelocity[i] << "\t" << data.velocity[i] << "\n";
        }
    } else {
        std::cout << "t(s)\t s(m)\t v(m/s)\n";
        for (size_t i = 0; i < data.time.size(); ++i) {
            std::cout << data.time[i] << "\t" << data.position[i] << "\t" << data.velocity[i] << "\n";
        }
    }
    std::cout << std::defaultfloat; // reset formatting
}