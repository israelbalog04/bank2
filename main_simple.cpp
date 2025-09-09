#include "Simulation.h"
#include <iostream>

int main() {
    // Configuration identique au TestSimulation.java
    const int CLIENT_ARRIVAL_INTERVAL = 5;
    const int MAX_SERVICE_TIME = 20;
    const int MIN_SERVICE_TIME = 10;
    const int CASHIER_COUNT = 3;
    const int SIMULATION_DURATION = 2000;
    const double PRIORITY_CLIENT_RATE = 0.1;
    const int CLIENT_PATIENCE_TIME = 7;

    std::cout << "=== Bank Simulation C++ (Ported from Java) ===" << std::endl;

    // Créer l'entrée de simulation
    auto simulationEntry = std::make_unique<BankSim::SimulationEntry>(
        SIMULATION_DURATION, CASHIER_COUNT, MIN_SERVICE_TIME,
        MAX_SERVICE_TIME, CLIENT_ARRIVAL_INTERVAL, PRIORITY_CLIENT_RATE, CLIENT_PATIENCE_TIME
    );

    // Créer et lancer la simulation
    BankSim::Simulation simulation(std::move(simulationEntry));
    simulation.simulate();
    
    // Afficher les résultats
    std::cout << simulation.simulationResults() << std::endl;

    return 0;
}