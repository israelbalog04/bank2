#include "Queue.h"
#include <algorithm>

namespace BankSim {
    
    void Queue::addClient(const ClientData& client) {
        clients.push_back(client);
    }
    
    ClientData Queue::getNextClient() {
        if (clients.empty()) {
            return ClientData(); // Return default client
        }
        
        ClientData client = clients.front();
        clients.pop_front();
        return client;
    }
    
    ClientData Queue::getPriorityClient() {
        for (auto it = clients.begin(); it != clients.end(); ++it) {
            if (it->isPriority) {
                ClientData client = *it;
                clients.erase(it);
                return client;
            }
        }
        return ClientData(); // No priority client found
    }
    
    bool Queue::hasPriorityClient() const {
        for (const auto& client : clients) {
            if (client.isPriority) {
                return true;
            }
        }
        return false;
    }
    
    void Queue::updateClientPatience() {
        for (auto& client : clients) {
            if (client.patienceTime > 0) {
                client.patienceTime--;
            }
        }
    }
    
    std::vector<ClientData> Queue::removeImpatientClients() {
        std::vector<ClientData> impatient;
        
        auto it = clients.begin();
        while (it != clients.end()) {
            if (it->patienceTime <= 0 && it->operationType != "withdraw" && it->operationType != "transfer") {
                impatient.push_back(*it);
                it = clients.erase(it);
            } else {
                ++it;
            }
        }
        
        return impatient;
    }
    
    std::vector<ClientData> Queue::getQueuedClients() const {
        return std::vector<ClientData>(clients.begin(), clients.end());
    }
    
    void Queue::clear() {
        clients.clear();
    }
    
    std::string Queue::toString() const {
        // TODO: Implement string representation
        return "Queue[size=" + std::to_string(clients.size()) + "]";
    }
}