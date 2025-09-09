#include "ClientModule.h"
#include "Client.h"
#include "VIPClient.h"
#include "Operations.h"
#include <chrono>

namespace BankSim {
    
    ClientModule::ClientModule() : nextClientId(1) {
        auto seed = std::chrono::steady_clock::now().time_since_epoch().count();
        randomEngine.seed(seed);
        realDist = std::uniform_real_distribution<double>(0.0, 1.0);
    }
    
    bool ClientModule::initialize(const SimulationConfig& config) {
        this->config = config;
        nextClientId = 1;
        return true;
    }
    
    void ClientModule::reset() {
        nextClientId = 1;
    }
    
    bool ClientModule::processEvent(const SimulationEvent& event) {
        // TODO: Handle events like "create_client", etc.
        return true;
    }
    
    std::string ClientModule::getStateJson() const {
        return "{\"module\":\"client\",\"nextId\":" + std::to_string(nextClientId) + "}";
    }
    
    void ClientModule::update(int currentTime) {
        // Nothing to update in client module
    }
    
    ClientData ClientModule::generateRandomClient(int currentTime) {
        // Generate random operation
        std::string operation = getRandomOperation();
        
        // Generate service time
        int serviceTime = generateServiceTime(config.minServiceTime, config.maxServiceTime);
        
        // Check if priority client
        bool isPriority = isClientPriority(config.priorityClientRate);
        
        // Create client data
        ClientData client(nextClientId++, currentTime, serviceTime, 
                         config.clientPatienceTime, isPriority, operation);
        
        return client;
    }
    
    bool ClientModule::isClientPriority(double priorityRate) const {
        return const_cast<std::uniform_real_distribution<double>&>(realDist)(const_cast<std::mt19937&>(randomEngine)) < priorityRate;
    }
    
    std::string ClientModule::getRandomOperation() const {
        int choice = getRandomInt(1, 3);
        switch (choice) {
            case 1: return "consultation";
            case 2: return "transfer";
            case 3: return "withdraw";
            default: return "consultation";
        }
    }
    
    int ClientModule::generateServiceTime(int minTime, int maxTime) const {
        return getRandomInt(minTime, maxTime);
    }
    
    int ClientModule::getRandomInt(int min, int max) const {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(const_cast<std::mt19937&>(randomEngine));
    }
}