#pragma once

#include "DataStructures.h"
#include <string>

namespace BankSim {
    
    class SimulationEngine {
    private:
        SimulationConfig config;
        bool initialized;
        bool running;
        
    public:
        SimulationEngine();
        virtual ~SimulationEngine() = default;
        
        // Configuration
        bool configure(const SimulationConfig& config);
        const SimulationConfig& getConfig() const { return config; }
        
        // Control
        bool start();
        void pause();
        void resume();
        void stop();
        void reset();
        
        // State
        bool isInitialized() const { return initialized; }
        bool isRunning() const { return running; }
        
        // Client generation logic
        bool shouldGenerateClient(int currentTime) const;
        
        // Event generation
        SimulationEvent createClientArrivalEvent(int timestamp, const std::string& clientData) const;
        SimulationEvent createServiceStartEvent(int timestamp, const std::string& serviceData) const;
        SimulationEvent createServiceEndEvent(int timestamp, const std::string& serviceData) const;
        
        // Utility
        std::string getEngineStatus() const;
    };
}