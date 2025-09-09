#pragma once

#include "AbstractOperation.h"

namespace BankSim {
    
    class Consultation : public AbstractOperation {
    public:
        Consultation(int serviceTime);
        virtual ~Consultation() = default;
        
        bool isUrgent() const override { return false; }
        std::string getDescription() const override;
    };
    
    class Transfer : public AbstractOperation {
    public:
        Transfer(int serviceTime);
        virtual ~Transfer() = default;
        
        bool isUrgent() const override { return true; }
        std::string getDescription() const override;
    };
    
    class Withdraw : public AbstractOperation {
    public:
        Withdraw(int serviceTime);
        virtual ~Withdraw() = default;
        
        bool isUrgent() const override { return true; }
        std::string getDescription() const override;
    };
}