#pragma once

#include "ModuleInterface.h"
#include <random>

namespace BankSim {
    
    class ClientModule : public IClientModule {
    private:
        SimulationConfig config;
        std::mt19937 randomEngine;
        std::uniform_real_distribution<double> realDist;
        int nextClientId;
        
    public:
        ClientModule();
        virtual ~ClientModule() = default;
        
        // IModule interface
        bool processEvent(const SimulationEvent& event) override;
        std::string getStateJson() const override;
        void update(int currentTime) override;
        bool initialize(const SimulationConfig& config) override;
        void reset() override;
        std::string getModuleName() const override { return "ClientModule"; }
        
        // IClientModule interface
        ClientData generateRandomClient(int currentTime) override;
        bool isClientPriority(double priorityRate) const override;
        std::string getRandomOperation() const override;
        int generateServiceTime(int minTime, int maxTime) const override;
        
    private:
        int getRandomInt(int min, int max) const;
    };
}