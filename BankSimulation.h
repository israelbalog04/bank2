#pragma once
#include <vector>
#include <deque>
#include <memory>
#include <random>
#include <iostream>
#include <sstream>

namespace BankSim {

// Forward declarations
class AbstractClient;
class AbstractOperation;
class Cashier;
class Queue;
class Bank;
class StatisticManager;
class SimulationUtility;

// =============================================================================
// OPERATIONS
// =============================================================================

class AbstractOperation {
protected:
    int serviceTime;

public:
    AbstractOperation(int serviceTime) : serviceTime(serviceTime) {}
    virtual ~AbstractOperation() = default;
    
    virtual bool isUrgent() const = 0;
    virtual std::string getType() const = 0;
    
    int getServiceTime() const { return serviceTime; }
};

class Consultation : public AbstractOperation {
public:
    Consultation(int serviceTime) : AbstractOperation(serviceTime) {}
    bool isUrgent() const override { return false; }
    std::string getType() const override { return "Consultation"; }
};

class Transfer : public AbstractOperation {
public:
    Transfer(int serviceTime) : AbstractOperation(serviceTime) {}
    bool isUrgent() const override { return true; }
    std::string getType() const override { return "Transfer"; }
};

class Withdraw : public AbstractOperation {
public:
    Withdraw(int serviceTime) : AbstractOperation(serviceTime) {}
    bool isUrgent() const override { return true; }
    std::string getType() const override { return "Withdraw"; }
};

// =============================================================================
// CLIENTS
// =============================================================================

class AbstractClient {
protected:
    int arrivalTime;
    int departureTime;
    int serviceStartTime;
    int patienceTime;
    std::unique_ptr<AbstractOperation> operation;

public:
    AbstractClient(int arrivalTime, std::unique_ptr<AbstractOperation> op, int patience)
        : arrivalTime(arrivalTime), departureTime(-1), serviceStartTime(-1), 
          patienceTime(patience), operation(std::move(op)) {}
    
    virtual ~AbstractClient() = default;
    virtual bool isPriority() const = 0;
    
    bool isPatient() const {
        return patienceTime > 0 || operation->isUrgent();
    }
    
    void decrementPatience() { if (patienceTime > 0) patienceTime--; }
    
    // Getters and setters
    int getArrivalTime() const { return arrivalTime; }
    int getDepartureTime() const { return departureTime; }
    int getServiceStartTime() const { return serviceStartTime; }
    int getPatienceTime() const { return patienceTime; }
    AbstractOperation* getOperation() const { return operation.get(); }
    
    void setDepartureTime(int time) { departureTime = time; }
    void setServiceStartTime(int time) { serviceStartTime = time; }
    
    std::string toString() const {
        std::stringstream ss;
        ss << (isPriority() ? "Priority " : "") << "Client[arrival : " << arrivalTime 
           << ", patience time : " << patienceTime << ", Operation : " << operation->getType() << "]";
        return ss.str();
    }
};

class Client : public AbstractClient {
public:
    Client(int arrivalTime, std::unique_ptr<AbstractOperation> op, int patience)
        : AbstractClient(arrivalTime, std::move(op), patience) {}
    
    bool isPriority() const override { return false; }
};

class VIPClient : public AbstractClient {
public:
    VIPClient(int arrivalTime, std::unique_ptr<AbstractOperation> op, int patience)
        : AbstractClient(arrivalTime, std::move(op), patience) {}
    
    bool isPriority() const override { return true; }
};

// =============================================================================
// BANK INFRASTRUCTURE
// =============================================================================

class Cashier {
private:
    AbstractClient* servingClient;
    int remainingServiceTime;

public:
    Cashier() : servingClient(nullptr), remainingServiceTime(0) {}
    
    bool isFree() const { return servingClient == nullptr; }
    bool serviceFinished() const { return !isFree() && remainingServiceTime == 0; }
    
    void serve(AbstractClient* client) {
        servingClient = client;
        remainingServiceTime = client->getOperation()->getServiceTime();
    }
    
    void work() {
        if (!isFree() && remainingServiceTime > 0) {
            remainingServiceTime--;
        }
    }
    
    AbstractClient* getServingClient() const { return servingClient; }
    void setServingClient(AbstractClient* client) { servingClient = client; }
    int getRemainingServiceTime() const { return remainingServiceTime; }
    
    std::string toString() const {
        return "Cashier[Remains : " + std::to_string(remainingServiceTime) + "]";
    }
};

class Queue {
private:
    std::deque<std::unique_ptr<AbstractClient>> clients;

public:
    void addQueueLast(std::unique_ptr<AbstractClient> client) {
        clients.push_back(std::move(client));
    }
    
    std::unique_ptr<AbstractClient> getQueueFirst() {
        if (clients.empty()) return nullptr;
        auto client = std::move(clients.front());
        clients.pop_front();
        return client;
    }
    
    AbstractClient* findPriorityClient() {
        for (auto& client : clients) {
            if (client->isPriority()) {
                return client.get();
            }
        }
        return nullptr;
    }
    
    std::unique_ptr<AbstractClient> removePriorityClient(AbstractClient* target) {
        for (auto it = clients.begin(); it != clients.end(); ++it) {
            if (it->get() == target) {
                auto client = std::move(*it);
                clients.erase(it);
                return client;
            }
        }
        return nullptr;
    }
    
    void updateClientPatience() {
        for (auto& client : clients) {
            client->decrementPatience();
        }
    }
    
    std::vector<std::unique_ptr<AbstractClient>> removeImpatientClients() {
        std::vector<std::unique_ptr<AbstractClient>> impatientClients;
        
        auto it = clients.begin();
        while (it != clients.end()) {
            if (!(*it)->isPatient()) {
                impatientClients.push_back(std::move(*it));
                it = clients.erase(it);
            } else {
                ++it;
            }
        }
        
        return impatientClients;
    }
    
    bool isEmpty() const { return clients.empty(); }
    size_t size() const { return clients.size(); }
    
    std::string toString() const {
        std::stringstream ss;
        for (const auto& client : clients) {
            ss << client->toString() << "-->";
        }
        return ss.str();
    }
};

class Bank {
private:
    std::vector<std::unique_ptr<Cashier>> cashiers;
    std::unique_ptr<Queue> queue;

public:
    Bank(int cashierCount) : queue(std::make_unique<Queue>()) {
        for (int i = 0; i < cashierCount; i++) {
            cashiers.push_back(std::make_unique<Cashier>());
        }
    }
    
    Cashier* getFreeCashier() {
        for (auto& cashier : cashiers) {
            if (cashier->isFree()) {
                return cashier.get();
            }
        }
        return nullptr;
    }
    
    std::vector<Cashier*> getCashiers() {
        std::vector<Cashier*> result;
        for (auto& cashier : cashiers) {
            result.push_back(cashier.get());
        }
        return result;
    }
    
    Queue* getQueue() { return queue.get(); }
};

// =============================================================================
// STATISTICS
// =============================================================================

class StatisticManager {
private:
    std::vector<std::unique_ptr<AbstractClient>> servedClients;
    std::vector<std::unique_ptr<AbstractClient>> nonServedClients;
    int simulationDuration;
    int occupiedCashier;
    int currentSimulationId;

public:
    StatisticManager() : simulationDuration(0), occupiedCashier(0), currentSimulationId(-1) {}
    
    void simulationDurationRecord() { simulationDuration++; }
    void cashierOccupationRecord() { occupiedCashier++; }
    
    void registerServedClient(std::unique_ptr<AbstractClient> client) {
        servedClients.push_back(std::move(client));
    }
    
    void registerNonServedClient(std::unique_ptr<AbstractClient> client) {
        nonServedClients.push_back(std::move(client));
    }
    
    int servedClientCount() const { return servedClients.size(); }
    int nonServedClientCount() const { return nonServedClients.size(); }
    
    double calculateAverageClientWaitingTime() const {
        if (servedClients.empty()) return 0.0;
        
        double totalWaitTime = 0.0;
        for (const auto& client : servedClients) {
            int waitTime = client->getServiceStartTime() - client->getArrivalTime();
            totalWaitTime += waitTime;
        }
        return totalWaitTime / servedClients.size();
    }
    
    double calculateAverageClientServiceTime() const {
        if (servedClients.empty()) return 0.0;
        
        double totalServiceTime = 0.0;
        for (const auto& client : servedClients) {
            totalServiceTime += client->getOperation()->getServiceTime();
        }
        return totalServiceTime / servedClients.size();
    }
    
    double calculateAverageCashierOccupationRate(int cashierCount) const {
        if (simulationDuration == 0) return 0.0;
        return (static_cast<double>(occupiedCashier) / (simulationDuration * cashierCount)) * 100.0;
    }
    
    double calculateClientSatisfactionRate() const {
        int totalClients = servedClients.size() + nonServedClients.size();
        if (totalClients == 0) return 0.0;
        return (static_cast<double>(servedClients.size()) / totalClients) * 100.0;
    }
    
    // Database methods
    void setCurrentSimulationId(int id) { currentSimulationId = id; }
    int getCurrentSimulationId() const { return currentSimulationId; }
    
    // Get statistics as record for database
    struct Statistics {
        int duration;
        int cashierCount;
        int totalClients;
        int servedClients;
        int nonServedClients;
        double averageWaitingTime;
        double averageServiceTime;
        double cashierOccupationRate;
        double clientSatisfactionRate;
    };
    
    Statistics getStatistics(int cashierCount) const {
        Statistics stats;
        stats.duration = simulationDuration;
        stats.cashierCount = cashierCount;
        stats.totalClients = servedClients.size() + nonServedClients.size();
        stats.servedClients = servedClients.size();
        stats.nonServedClients = nonServedClients.size();
        stats.averageWaitingTime = calculateAverageClientWaitingTime();
        stats.averageServiceTime = calculateAverageClientServiceTime();
        stats.cashierOccupationRate = calculateAverageCashierOccupationRate(cashierCount);
        stats.clientSatisfactionRate = calculateClientSatisfactionRate();
        return stats;
    }
    
    // Get client data for database
    const std::vector<std::unique_ptr<AbstractClient>>& getServedClients() const { return servedClients; }
    const std::vector<std::unique_ptr<AbstractClient>>& getNonServedClients() const { return nonServedClients; }
};

// =============================================================================
// UTILITY
// =============================================================================

class SimulationUtility {
private:
    static std::random_device rd;
    static std::mt19937 gen;

public:
    static int getRandomNumber(int min, int max) {
        std::uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }
    
    static std::unique_ptr<AbstractOperation> getRandomOperation(int serviceTime) {
        int choice = getRandomNumber(1, 3);
        switch (choice) {
            case 1: return std::make_unique<Consultation>(serviceTime);
            case 2: return std::make_unique<Transfer>(serviceTime);
            case 3: return std::make_unique<Withdraw>(serviceTime);
            default: return std::make_unique<Consultation>(serviceTime);
        }
    }
    
    static bool isPriorityClient(double priorityRate) {
        std::uniform_real_distribution<> dis(0.0, 1.0);
        return dis(gen) < priorityRate;
    }
    
    static void printBankStat(int currentTime, Bank* bank) {
        std::cout << "########### At time : " << currentTime << " ##########\n";
        std::cout << "Queue size[" << bank->getQueue()->size() << "] : " 
                  << bank->getQueue()->toString() << "\n";
        std::cout << "Cashiers : ";
        for (auto cashier : bank->getCashiers()) {
            std::cout << cashier->toString();
        }
        std::cout << "\n";
    }
    
    static void printClientArrival(int currentTime, bool servedImmediately) {
        if (servedImmediately) {
            std::cout << "A new client arrives and is served immediately.\n";
        } else {
            std::cout << "A new client arrives and joins the queue.\n";
        }
    }
    
    static void printClientDeparture(int currentTime) {
        std::cout << "A client leaves after service.\n";
    }
    
    static void printClientDepartureWithoutBeingServed(int currentTime) {
        std::cout << "A client leaves without being served.\n";
    }
    
    static void printServiceTimeTrace(int currentTime, int serviceTime) {
        std::cout << "Start service for " << serviceTime << " time units.\n";
    }
};

}  // namespace BankSim