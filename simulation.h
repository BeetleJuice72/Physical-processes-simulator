// simulation.h
// Header file for physics simulations
// Defines prototypes for simulation functions used in the physics simulator

#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <string>

// Structure to hold time series data for a simulation step
struct SimulationData {
    std::vector<double> time;     // Times at which results are recorded
    std::vector<double> position; // One‑dimensional position (or y position for the charge simulation)
    std::vector<double> velocity; // One‑dimensional velocity (or y velocity for the charge simulation)
    std::vector<double> xPosition;// For the charged particle simulation (x component)
    std::vector<double> xVelocity;// For the charged particle simulation (x component of velocity)
};

// Reads a floating point value from the user with basic error checking. The
// function will repeatedly prompt until the user provides a valid number.
double readDouble(const std::string &prompt);

// Reads a positive floating point value from the user. Repeats until a
// strictly positive number is provided.
double readPositiveDouble(const std::string &prompt);

// Runs the free fall simulation with linear air resistance. Prompts the user
// for mass, drag coefficient, initial height, time step and total simulation time.
// Returns a data structure containing the recorded positions and velocities.
SimulationData simulateFallingBody();

// Runs the simple harmonic oscillator (spring) simulation. Prompts the user
// for mass, spring constant, initial displacement, initial velocity, time step and total simulation time.
SimulationData simulateSpring();

// Runs the constant acceleration simulation. Prompts the user for initial
// position, initial velocity, acceleration, time step and total simulation time.
SimulationData simulateConstantAcceleration();

// Runs the charged particle simulation in a uniform electric field. Prompts the
// user for mass, charge, electric field strength, initial x velocity, time step and total simulation time.
SimulationData simulateChargedParticle();

// Displays the recorded data in tabular form. If xPosition contains data, the
// function will print both x and y positions; otherwise only the one‑dimensional
// values are printed.
void displayResults(const SimulationData &data);

#endif // SIMULATION_H