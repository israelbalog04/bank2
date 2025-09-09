#include "StatisticsModule.h"
#include "Reporter.h"

namespace BankSim {
    
    StatisticsModule::StatisticsModule() {
        statisticManager = std::make_unique<StatisticManager>();
    }
    
    bool StatisticsModule::initialize(const SimulationConfig& config) {
        this->config = config;
        if (statisticManager) {
            statisticManager->reset();
        }
        return true;
    }
    
    void StatisticsModule::reset() {
        if (statisticManager) {
            statisticManager->reset();
        }
    }
    
    bool StatisticsModule::processEvent(const SimulationEvent& event) {
        // TODO: Process statistics-related events
        return true;
    }
    
    std::string StatisticsModule::getStateJson() const {
        if (!statisticManager) return "{}";
        
        auto stats = statisticManager->calculateCurrentStatistics();
        return "{\"module\":\"statistics\",\"served\":" + 
               std::to_string(stats.servedClients) + 
               ",\"total\":" + std::to_string(stats.totalClients) + "}";
    }
    
    void StatisticsModule::update(int currentTime) {
        if (statisticManager) {
            statisticManager->incrementSimulationTime();
        }
    }
    
    void StatisticsModule::recordClientServed(const ClientData& client, int waitTime, int serviceTime) {
        if (statisticManager) {
            statisticManager->addServedClient(client, waitTime, serviceTime);
        }
    }
    
    void StatisticsModule::recordClientLeft(const ClientData& client) {
        if (statisticManager) {
            statisticManager->addNonServedClient(client);
        }
    }
    
    void StatisticsModule::recordCashierOccupation(int cashierCount, int occupiedCount) {
        if (statisticManager) {
            statisticManager->recordOccupation(cashierCount, occupiedCount);
        }
    }
    
    Statistics StatisticsModule::calculateStatistics() const {
        if (statisticManager) {
            return statisticManager->calculateCurrentStatistics();
        }
        return Statistics();
    }
    
    std::string StatisticsModule::generateReport() const {
        if (!statisticManager) return "No statistics available";
        
        auto stats = statisticManager->calculateCurrentStatistics();
        Reporter reporter(ReportFormat::CONSOLE);
        return reporter.generateReport(stats);
    }
}