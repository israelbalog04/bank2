#pragma once

#include "Cashier.h"
#include "Queue.h"
#include "DataStructures.h"
#include <vector>
#include <memory>

namespace BankSim {
    
    class Bank {
    private:
        std::vector<std::unique_ptr<Cashier>> cashiers;
        std::unique_ptr<Queue> queue;
        
    public:
        Bank(int cashierCount);
        virtual ~Bank() = default;
        
        // Cashier management
        Cashier* getFreeCashier();
        const std::vector<std::unique_ptr<Cashier>>& getCashiers() const { return cashiers; }
        
        // Queue management
        Queue* getQueue() { return queue.get(); }
        const Queue* getQueue() const { return queue.get(); }
        
        // Client management
        bool assignClientToCashier(const ClientData& client);
        void addClientToQueue(const ClientData& client);
        
        // State queries
        BankState getCurrentState(int currentTime) const;
        std::string toString() const;
        
        // Update all cashiers
        void update();
        
        // Get completed services
        std::vector<ClientData> getCompletedServices();
    };
}