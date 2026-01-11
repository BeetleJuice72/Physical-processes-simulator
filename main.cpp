// main.cpp
// Entry point for the physics simulator game. Provides a console menu
// allowing users to choose between different physical process simulations.

#include "simulation.h"
#include <iostream>

// Displays the main menu and returns the user's choice
static int showMenu() {
    std::cout << "\n===== Меню симулятора физических процессов =====\n";
    std::cout << "1. Падение тела с сопротивлением воздуха\n";
    std::cout << "2. Модель пружины (колебания)\n";
    std::cout << "3. Движение с постоянным ускорением\n";
    std::cout << "4. Движение заряда в однородном электрическом поле\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите пункт меню (0-4): ";
    int choice;
    std::cin >> choice;
    // discard rest of input line to avoid issues
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

int main() {
    std::cout << "Добро пожаловать в симулятор физических процессов!\n";
    while (true) {
        int choice = showMenu();
        SimulationData data;
        switch (choice) {
            case 1:
                data = simulateFallingBody();
                displayResults(data);
                break;
            case 2:
                data = simulateSpring();
                displayResults(data);
                break;
            case 3:
                data = simulateConstantAcceleration();
                displayResults(data);
                break;
            case 4:
                data = simulateChargedParticle();
                displayResults(data);
                break;
            case 0:
                std::cout << "Выход из программы. До свидания!\n";
                return 0;
            default:
                std::cout << "Неверный выбор. Пожалуйста, введите число от 0 до 4.\n";
                break;
        }
    }
    return 0;
}