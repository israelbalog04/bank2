#pragma once

#include "ModuleInterface.h"
#include "Bank.h"
#include <memory>

namespace BankSim {
    
    class BankingModule : public IBankingModule {
    private:
        std::unique_ptr<Bank> bank;
        SimulationConfig config;
        std::vector<ClientData> completedClients;
        std::vector<ClientData> impatientClients;
        
    public:
        BankingModule();
        virtual ~BankingModule() = default;
        
        // IModule interface
        bool processEvent(const SimulationEvent& event) override;
        std::string getStateJson() const override;
        void update(int currentTime) override;
        bool initialize(const SimulationConfig& config) override;
        void reset() override;
        std::string getModuleName() const override { return "BankingModule"; }
        
        // IBankingModule interface
        BankState getBankState() const override;
        bool addClientToQueue(const ClientData& client) override;
        bool assignClientToCashier(const ClientData& client) override;
        std::vector<ClientData> getCompletedClients() const override;
        std::vector<ClientData> getImpatientClients() const override;
    };
}