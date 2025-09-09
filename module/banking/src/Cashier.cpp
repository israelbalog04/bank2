#include "Cashier.h"

namespace BankSim {
    
    Cashier::Cashier(int id) : cashierId(id), busy(false), remainingServiceTime(0), hasCurrentClient(false) {
    }
    
    bool Cashier::serve(const ClientData& client) {
        if (busy) return false;
        
        currentClient = client;
        hasCurrentClient = true;
        remainingServiceTime = client.serviceTime;
        busy = true;
        
        return true;
    }
    
    ClientData Cashier::finishService() {
        ClientData finishedClient = currentClient;
        
        // Reset cashier state
        busy = false;
        hasCurrentClient = false;
        remainingServiceTime = 0;
        
        return finishedClient;
    }
    
    void Cashier::work() {
        if (busy && remainingServiceTime > 0) {
            remainingServiceTime--;
        }
    }
    
    CashierData Cashier::getCashierData() const {
        CashierData data(cashierId);
        data.isBusy = busy;
        data.remainingServiceTime = remainingServiceTime;
        data.clientId = hasCurrentClient ? currentClient.id : -1;
        return data;
    }
    
    void Cashier::reset() {
        busy = false;
        hasCurrentClient = false;
        remainingServiceTime = 0;
    }
    
    std::string Cashier::toString() const {
        // TODO: Implement string representation
        return "Cashier[" + std::to_string(cashierId) + "]";
    }
}