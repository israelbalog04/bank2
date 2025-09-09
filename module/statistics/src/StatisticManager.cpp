#include "StatisticManager.h"
#include <numeric>
#include <algorithm>

namespace BankSim {
    
    StatisticManager::StatisticManager() 
        : totalSimulationTime(0), totalCashierOccupationTime(0), totalCashierCount(0) {
    }
    
    void StatisticManager::addServedClient(const ClientData& client, int waitTime, int serviceTime) {
        servedClients.push_back(client);
        waitingTimes.push_back(waitTime);
        serviceTimes.push_back(serviceTime);
    }
    
    void StatisticManager::addNonServedClient(const ClientData& client) {
        nonServedClients.push_back(client);
    }
    
    void StatisticManager::recordOccupation(int cashierCount, int occupiedCount) {
        totalCashierCount = cashierCount;
        totalCashierOccupationTime += occupiedCount;
        incrementSimulationTime();
    }
    
    void StatisticManager::incrementSimulationTime() {
        totalSimulationTime++;
    }
    
    Statistics StatisticManager::calculateCurrentStatistics() const {
        Statistics stats;
        stats.totalClients = getTotalClientCount();
        stats.servedClients = getServedClientCount();
        stats.nonServedClients = getNonServedClientCount();
        stats.averageWaitingTime = calculateAverageWaitingTime();
        stats.averageServiceTime = calculateAverageServiceTime();
        stats.cashierOccupationRate = calculateCashierOccupationRate();
        stats.clientSatisfactionRate = calculateClientSatisfactionRate();
        stats.simulationDuration = totalSimulationTime;
        return stats;
    }
    
    double StatisticManager::calculateAverageWaitingTime() const {
        if (waitingTimes.empty()) {
            return 0.0;
        }
        return static_cast<double>(std::accumulate(waitingTimes.begin(), waitingTimes.end(), 0)) 
               / waitingTimes.size();
    }
    
    double StatisticManager::calculateAverageServiceTime() const {
        if (serviceTimes.empty()) {
            return 0.0;
        }
        return static_cast<double>(std::accumulate(serviceTimes.begin(), serviceTimes.end(), 0)) 
               / serviceTimes.size();
    }
    
    double StatisticManager::calculateCashierOccupationRate() const {
        if (totalSimulationTime == 0 || totalCashierCount == 0) {
            return 0.0;
        }
        return (static_cast<double>(totalCashierOccupationTime) / 
                (totalSimulationTime * totalCashierCount)) * 100.0;
    }
    
    double StatisticManager::calculateClientSatisfactionRate() const {
        int totalClients = getTotalClientCount();
        if (totalClients == 0) {
            return 0.0;
        }
        return (static_cast<double>(getServedClientCount()) / totalClients) * 100.0;
    }
    
    void StatisticManager::reset() {
        servedClients.clear();
        nonServedClients.clear();
        waitingTimes.clear();
        serviceTimes.clear();
        totalSimulationTime = 0;
        totalCashierOccupationTime = 0;
        totalCashierCount = 0;
    }
}