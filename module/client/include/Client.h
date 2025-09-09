#pragma once

#include "AbstractClient.h"

namespace BankSim {
    
    class Client : public AbstractClient {
    public:
        Client(int id, int arrival, std::unique_ptr<AbstractOperation> op, int patience);
        virtual ~Client() = default;
        
        // Override virtual methods
        bool isPriority() const override { return false; }
        std::string toString() const override;
    };
}