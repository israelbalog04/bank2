#pragma once
#include "BankSimulation.h"
#include "SimulationEntry.h"
#include "DatabaseManager.h"
#include <memory>
#include <sstream>

namespace BankSim {

class Simulation {
private:
    std::unique_ptr<Bank> bank;
    std::unique_ptr<StatisticManager> statisticManager;
    std::unique_ptr<SimulationEntry> simulationEntry;
    std::unique_ptr<DatabaseManager> dbManager;

public:
    Simulation(std::unique_ptr<SimulationEntry> entry, bool useDatabase = true);
    
    void simulate();
    std::string simulationResults();
    void saveToDatabase();

private:
    void updateBank(int currentSystemTime);
    void serveClient(int currentSystemTime, Cashier* cashier, std::unique_ptr<AbstractClient> client);
    int generateRandomServiceTime();
    bool newClientArrival(int clientArrivalInterval, int simIter);
};

}