#include "Bank.h"

namespace BankSim {
    
    Bank::Bank(int cashierCount) {
        // Create cashiers
        for (int i = 0; i < cashierCount; i++) {
            cashiers.push_back(std::make_unique<Cashier>(i));
        }
        
        // Create queue
        queue = std::make_unique<Queue>();
    }
    
    Cashier* Bank::getFreeCashier() {
        for (auto& cashier : cashiers) {
            if (cashier->isFree()) {
                return cashier.get();
            }
        }
        return nullptr;
    }
    
    bool Bank::assignClientToCashier(const ClientData& client) {
        auto freeCashier = getFreeCashier();
        if (freeCashier) {
            return freeCashier->serve(client);
        }
        return false;
    }
    
    void Bank::addClientToQueue(const ClientData& client) {
        queue->addClient(client);
    }
    
    BankState Bank::getCurrentState(int currentTime) const {
        BankState state(currentTime, cashiers.size());
        
        // Fill cashier states
        for (size_t i = 0; i < cashiers.size(); i++) {
            state.cashiers[i] = cashiers[i]->getCashierData();
        }
        
        // Fill queue state
        state.queueSize = queue->size();
        state.queuedClients = queue->getQueuedClients();
        
        return state;
    }
    
    void Bank::update() {
        // Update all cashiers (work one time unit)
        for (auto& cashier : cashiers) {
            cashier->work();
        }
    }
    
    std::vector<ClientData> Bank::getCompletedServices() {
        std::vector<ClientData> completed;
        
        for (auto& cashier : cashiers) {
            if (cashier->serviceFinished()) {
                completed.push_back(cashier->finishService());
            }
        }
        
        return completed;
    }
    
    std::string Bank::toString() const {
        // TODO: Implement JSON representation
        return "{}";
    }
}