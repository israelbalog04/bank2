#include "DataStructures.h"
#include "BankingModule.h"
#include "ClientModule.h"
#include "SimulationModule.h"
#include "StatisticsModule.h"
#include <iostream>
#include <memory>

int main() {
    std::cout << "=== Bank Simulation C++ ===" << std::endl;
    
    // Configuration
    BankSim::SimulationConfig config(1000, 3, 10, 20, 5, 0.1, 7);
    
    // Create modules
    auto bankingModule = std::make_unique<BankSim::BankingModule>();
    auto clientModule = std::make_unique<BankSim::ClientModule>();
    auto simulationModule = std::make_unique<BankSim::SimulationModule>();
    auto statisticsModule = std::make_unique<BankSim::StatisticsModule>();
    
    // Initialize all modules
    bankingModule->initialize(config);
    clientModule->initialize(config);
    simulationModule->initialize(config);
    statisticsModule->initialize(config);
    
    std::cout << "Modules initialized successfully!" << std::endl;
    std::cout << "Starting simulation..." << std::endl;
    
    // Main simulation loop
    for (int currentTime = 0; currentTime <= config.simulationDuration; currentTime++) {
        
        // Update all modules
        bankingModule->update(currentTime);
        clientModule->update(currentTime);
        simulationModule->update(currentTime);
        statisticsModule->update(currentTime);
        
        // Check for new client arrival
        if (simulationModule->shouldGenerateClient(currentTime, config.clientArrivalInterval)) {
            auto newClient = clientModule->generateRandomClient(currentTime);
            
            // Try to assign to cashier, otherwise add to queue
            if (!bankingModule->assignClientToCashier(newClient)) {
                bankingModule->addClientToQueue(newClient);
            }
        }
        
        // Process completed services
        auto completedClients = bankingModule->getCompletedClients();
        for (const auto& client : completedClients) {
            int waitTime = client.arrivalTime; // This should be calculated properly
            statisticsModule->recordClientServed(client, waitTime, client.serviceTime);
        }
        
        // Process impatient clients
        auto impatientClients = bankingModule->getImpatientClients();
        for (const auto& client : impatientClients) {
            statisticsModule->recordClientLeft(client);
        }
        
        // Record cashier occupation
        auto bankState = bankingModule->getBankState();
        int occupiedCount = 0;
        for (const auto& cashier : bankState.cashiers) {
            if (cashier.isBusy) occupiedCount++;
        }
        statisticsModule->recordCashierOccupation(config.cashierCount, occupiedCount);
        
        // Print status every 100 time units
        if (currentTime % 100 == 0) {
            std::cout << "Time: " << currentTime 
                      << ", Queue: " << bankState.queueSize 
                      << ", Occupied cashiers: " << occupiedCount << std::endl;
        }
    }
    
    std::cout << "Simulation completed!" << std::endl;
    std::cout << "\n" << statisticsModule->generateReport() << std::endl;
    
    return 0;
}