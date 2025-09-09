#pragma once

#include "AbstractClient.h"

namespace BankSim {
    
    class VIPClient : public AbstractClient {
    public:
        VIPClient(int id, int arrival, std::unique_ptr<AbstractOperation> op, int patience);
        virtual ~VIPClient() = default;
        
        // Override virtual methods
        bool isPriority() const override { return true; }
        std::string toString() const override;
    };
}