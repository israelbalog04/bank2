#pragma once

#include "DataStructures.h"
#include "Metrics.h"
#include <vector>

namespace BankSim {
    
    class StatisticManager {
    private:
        std::vector<ClientData> servedClients;
        std::vector<ClientData> nonServedClients;
        std::vector<int> waitingTimes;
        std::vector<int> serviceTimes;
        
        // Occupation tracking
        int totalSimulationTime;
        int totalCashierOccupationTime;
        int totalCashierCount;
        
        Metrics currentMetrics;
        
    public:
        StatisticManager();
        virtual ~StatisticManager() = default;
        
        // Data collection
        void addServedClient(const ClientData& client, int waitTime, int serviceTime);
        void addNonServedClient(const ClientData& client);
        void recordOccupation(int cashierCount, int occupiedCount);
        void incrementSimulationTime();
        
        // Statistics calculation
        Statistics calculateCurrentStatistics() const;
        
        // Individual metrics
        double calculateAverageWaitingTime() const;
        double calculateAverageServiceTime() const;
        double calculateCashierOccupationRate() const;
        double calculateClientSatisfactionRate() const;
        
        // Getters
        int getServedClientCount() const { return servedClients.size(); }
        int getNonServedClientCount() const { return nonServedClients.size(); }
        int getTotalClientCount() const { return servedClients.size() + nonServedClients.size(); }
        
        // Reset
        void reset();
        
        // Data export
        const std::vector<ClientData>& getServedClients() const { return servedClients; }
        const std::vector<ClientData>& getNonServedClients() const { return nonServedClients; }
    };
}