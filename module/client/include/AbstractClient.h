#pragma once

#include "DataStructures.h"
#include "AbstractOperation.h"
#include <memory>

namespace BankSim {
    
    class AbstractClient {
    protected:
        int clientId;
        int arrivalTime;
        int serviceStartTime;
        int departureTime;
        std::unique_ptr<AbstractOperation> operation;
        int patienceTime;
        
    public:
        AbstractClient(int id, int arrival, std::unique_ptr<AbstractOperation> op, int patience);
        virtual ~AbstractClient() = default;
        
        // Pure virtual method
        virtual bool isPriority() const = 0;
        
        // Common methods
        virtual void reducePatience();
        virtual bool isPatient() const;
        
        // Getters/Setters
        int getId() const { return clientId; }
        int getArrivalTime() const { return arrivalTime; }
        int getServiceStartTime() const { return serviceStartTime; }
        void setServiceStartTime(int time) { serviceStartTime = time; }
        int getDepartureTime() const { return departureTime; }
        void setDepartureTime(int time) { departureTime = time; }
        int getPatienceTime() const { return patienceTime; }
        
        const AbstractOperation* getOperation() const { return operation.get(); }
        
        // Conversion
        ClientData toClientData() const;
        virtual std::string toString() const;
    };
}