#pragma once

#include "DataStructures.h"

namespace BankSim {
    
    class Cashier {
    private:
        int cashierId;
        bool busy;
        int remainingServiceTime;
        ClientData currentClient;
        bool hasCurrentClient;
        
    public:
        Cashier(int id);
        virtual ~Cashier() = default;
        
        // State queries
        bool isFree() const { return !busy; }
        bool isBusy() const { return busy; }
        bool serviceFinished() const { return busy && remainingServiceTime == 0; }
        
        // Client management
        bool serve(const ClientData& client);
        ClientData finishService();
        const ClientData& getCurrentClient() const { return currentClient; }
        bool hasClient() const { return hasCurrentClient; }
        
        // Time management
        void work(); // Called each time unit
        int getRemainingTime() const { return remainingServiceTime; }
        
        // State representation
        CashierData getCashierData() const;
        std::string toString() const;
        
        // Reset cashier state
        void reset();
    };
}