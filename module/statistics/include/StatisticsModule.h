#pragma once

#include "ModuleInterface.h"
#include "StatisticManager.h"
#include <memory>

namespace BankSim {
    
    class StatisticsModule : public IStatisticsModule {
    private:
        std::unique_ptr<StatisticManager> statisticManager;
        SimulationConfig config;
        
    public:
        StatisticsModule();
        virtual ~StatisticsModule() = default;
        
        // IModule interface
        bool processEvent(const SimulationEvent& event) override;
        std::string getStateJson() const override;
        void update(int currentTime) override;
        bool initialize(const SimulationConfig& config) override;
        void reset() override;
        std::string getModuleName() const override { return "StatisticsModule"; }
        
        // IStatisticsModule interface
        void recordClientServed(const ClientData& client, int waitTime, int serviceTime) override;
        void recordClientLeft(const ClientData& client) override;
        void recordCashierOccupation(int cashierCount, int occupiedCount) override;
        Statistics calculateStatistics() const override;
        std::string generateReport() const override;
    };
}