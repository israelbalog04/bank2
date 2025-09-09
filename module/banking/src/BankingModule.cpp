#include "BankingModule.h"
#include <sstream>

namespace BankSim {
    
    BankingModule::BankingModule() : bank(nullptr) {
    }
    
    bool BankingModule::initialize(const SimulationConfig& config) {
        this->config = config;
        bank = std::make_unique<Bank>(config.cashierCount);
        completedClients.clear();
        impatientClients.clear();
        return true;
    }
    
    void BankingModule::reset() {
        if (bank) {
            bank = std::make_unique<Bank>(config.cashierCount);
        }
        completedClients.clear();
        impatientClients.clear();
    }
    
    bool BankingModule::processEvent(const SimulationEvent& event) {
        // TODO: Handle specific events like "assign_client", "complete_service", etc.
        return true;
    }
    
    std::string BankingModule::getStateJson() const {
        if (!bank) return "{}";
        
        std::ostringstream oss;
        oss << "{\"module\":\"banking\",\"state\":" << bank->toString() << "}";
        return oss.str();
    }
    
    void BankingModule::update(int currentTime) {
        if (!bank) return;
        
        // Clear previous frame's data
        completedClients.clear();
        impatientClients.clear();
        
        // Update all cashiers (decrement service time)
        bank->update();
        
        // Get completed services
        completedClients = bank->getCompletedServices();
        
        // Update client patience in queue and remove impatient ones
        bank->getQueue()->updateClientPatience();
        impatientClients = bank->getQueue()->removeImpatientClients();
        
        // Try to assign queued clients to free cashiers
        while (!bank->getQueue()->isEmpty()) {
            auto freeCashier = bank->getFreeCashier();
            if (!freeCashier) break;
            
            ClientData nextClient;
            if (bank->getQueue()->hasPriorityClient()) {
                nextClient = bank->getQueue()->getPriorityClient();
            } else {
                nextClient = bank->getQueue()->getNextClient();
            }
            
            freeCashier->serve(nextClient);
        }
    }
    
    BankState BankingModule::getBankState() const {
        if (!bank) return BankState();
        return bank->getCurrentState(0); // Time will be set by caller
    }
    
    bool BankingModule::addClientToQueue(const ClientData& client) {
        if (!bank) return false;
        bank->addClientToQueue(client);
        return true;
    }
    
    bool BankingModule::assignClientToCashier(const ClientData& client) {
        if (!bank) return false;
        return bank->assignClientToCashier(client);
    }
    
    std::vector<ClientData> BankingModule::getCompletedClients() const {
        return completedClients;
    }
    
    std::vector<ClientData> BankingModule::getImpatientClients() const {
        return impatientClients;
    }
}