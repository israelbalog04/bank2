#pragma once

#include "DataStructures.h"
#include <string>

namespace BankSim {
    
    // Base interface that all modules should implement for communication
    class IModule {
    public:
        virtual ~IModule() = default;
        
        // Process an event in JSON format
        virtual bool processEvent(const SimulationEvent& event) = 0;
        
        // Get current state as JSON string
        virtual std::string getStateJson() const = 0;
        
        // Update module (called each simulation tick)
        virtual void update(int currentTime) = 0;
        
        // Initialize module with configuration
        virtual bool initialize(const SimulationConfig& config) = 0;
        
        // Reset module to initial state
        virtual void reset() = 0;
        
        // Get module name for identification
        virtual std::string getModuleName() const = 0;
    };
    
    // Banking module specific interface
    class IBankingModule : public IModule {
    public:
        virtual BankState getBankState() const = 0;
        virtual bool addClientToQueue(const ClientData& client) = 0;
        virtual bool assignClientToCashier(const ClientData& client) = 0;
        virtual std::vector<ClientData> getCompletedClients() const = 0;
        virtual std::vector<ClientData> getImpatientClients() const = 0;
    };
    
    // Client module specific interface  
    class IClientModule : public IModule {
    public:
        virtual ClientData generateRandomClient(int currentTime) = 0;
        virtual bool isClientPriority(double priorityRate) const = 0;
        virtual std::string getRandomOperation() const = 0;
        virtual int generateServiceTime(int minTime, int maxTime) const = 0;
    };
    
    // Simulation module specific interface
    class ISimulationModule : public IModule {
    public:
        virtual bool shouldGenerateClient(int currentTime, int interval) const = 0;
        virtual void scheduleEvent(const SimulationEvent& event) = 0;
        virtual std::vector<SimulationEvent> getScheduledEvents(int currentTime) const = 0;
        virtual bool isSimulationComplete() const = 0;
    };
    
    // Statistics module specific interface
    class IStatisticsModule : public IModule {
    public:
        virtual void recordClientServed(const ClientData& client, int waitTime, int serviceTime) = 0;
        virtual void recordClientLeft(const ClientData& client) = 0;
        virtual void recordCashierOccupation(int cashierCount, int occupiedCount) = 0;
        virtual Statistics calculateStatistics() const = 0;
        virtual std::string generateReport() const = 0;
    };
}