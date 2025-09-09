#pragma once

#include <string>

namespace BankSim {
    
    class AbstractOperation {
    protected:
        int serviceTime;
        std::string operationType;
        
    public:
        AbstractOperation(int time, const std::string& type);
        virtual ~AbstractOperation() = default;
        
        // Pure virtual methods
        virtual bool isUrgent() const = 0;
        virtual std::string getDescription() const = 0;
        
        // Getters
        int getServiceTime() const { return serviceTime; }
        const std::string& getOperationType() const { return operationType; }
        
        // String representation
        virtual std::string toString() const;
    };
}