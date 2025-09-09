#pragma once

namespace BankSim {

class SimulationEntry {
private:
    int simulationDuration;
    int cashierCount;
    int minServiceTime;
    int maxServiceTime;
    int clientArrivalInterval;
    double priorityClientRate;
    int clientPatienceTime;

public:
    SimulationEntry(int duration, int cashiers, int minService, int maxService, 
                   int arrivalInterval, double priorityRate, int patience)
        : simulationDuration(duration), cashierCount(cashiers), 
          minServiceTime(minService), maxServiceTime(maxService),
          clientArrivalInterval(arrivalInterval), priorityClientRate(priorityRate),
          clientPatienceTime(patience) {}

    // Getters
    int getSimulationDuration() const { return simulationDuration; }
    int getCashierCount() const { return cashierCount; }
    int getMinServiceTime() const { return minServiceTime; }
    int getMaxServiceTime() const { return maxServiceTime; }
    int getClientArrivalInterval() const { return clientArrivalInterval; }
    double getPriorityClientRate() const { return priorityClientRate; }
    int getClientPatienceTime() const { return clientPatienceTime; }
};

}