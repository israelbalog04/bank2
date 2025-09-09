#pragma once

#include "DataStructures.h"
#include <deque>
#include <vector>

namespace BankSim {
    
    class Queue {
    private:
        std::deque<ClientData> clients;
        
    public:
        Queue() = default;
        virtual ~Queue() = default;
        
        // Basic queue operations
        bool isEmpty() const { return clients.empty(); }
        size_t size() const { return clients.size(); }
        
        // Add client to queue
        void addClient(const ClientData& client);
        
        // Remove clients from queue
        ClientData getNextClient(); // FIFO
        ClientData getPriorityClient(); // First VIP client found
        bool hasPriorityClient() const;
        
        // Client management
        void updateClientPatience(); // Decrease patience of all clients
        std::vector<ClientData> removeImpatientClients(); // Remove clients with 0 patience
        
        // State queries
        std::vector<ClientData> getQueuedClients() const;
        std::string toString() const;
        
        // Reset queue
        void clear();
    };
}