#pragma once

#include <string>
#include <vector>

namespace BankSim {
    
    // Common data structures shared between all modules
    
    struct ClientData {
        int id;
        int arrivalTime;
        int serviceTime;
        int patienceTime;
        bool isPriority;
        std::string operationType; // "consultation", "transfer", "withdraw"
        
        ClientData(int id = 0, int arrival = 0, int service = 0, int patience = 7, 
                  bool priority = false, const std::string& op = "consultation")
            : id(id), arrivalTime(arrival), serviceTime(service), 
              patienceTime(patience), isPriority(priority), operationType(op) {}
    };
    
    struct CashierData {
        int id;
        bool isBusy;
        int remainingServiceTime;
        int clientId; // -1 if no client
        
        CashierData(int id = 0) 
            : id(id), isBusy(false), remainingServiceTime(0), clientId(-1) {}
    };
    
    struct BankState {
        int currentTime;
        std::vector<CashierData> cashiers;
        int queueSize;
        std::vector<ClientData> queuedClients;
        
        BankState(int time = 0, int cashierCount = 3) 
            : currentTime(time), queueSize(0) {
            for(int i = 0; i < cashierCount; i++) {
                cashiers.emplace_back(i);
            }
        }
    };
    
    struct SimulationEvent {
        int timestamp;
        std::string eventType; // "client_arrival", "service_start", "service_end", "client_leave"
        std::string data; // JSON formatted data
        
        SimulationEvent(int time = 0, const std::string& type = "", const std::string& d = "")
            : timestamp(time), eventType(type), data(d) {}
    };
    
    struct Statistics {
        int totalClients;
        int servedClients;
        int nonServedClients;
        double avgWaitingTime;
        double avgServiceTime;
        double cashierOccupationRate;
        double clientSatisfactionRate;
        
        Statistics() : totalClients(0), servedClients(0), nonServedClients(0),
                      avgWaitingTime(0.0), avgServiceTime(0.0), 
                      cashierOccupationRate(0.0), clientSatisfactionRate(0.0) {}
    };
    
    struct SimulationConfig {
        int simulationDuration;
        int cashierCount;
        int minServiceTime;
        int maxServiceTime;
        int clientArrivalInterval;
        double priorityClientRate;
        int clientPatienceTime;
        
        SimulationConfig(int duration = 1000, int cashiers = 3, int minTime = 10, 
                        int maxTime = 20, int interval = 5, double priorityRate = 0.1, 
                        int patience = 7)
            : simulationDuration(duration), cashierCount(cashiers), 
              minServiceTime(minTime), maxServiceTime(maxTime),
              clientArrivalInterval(interval), priorityClientRate(priorityRate),
              clientPatienceTime(patience) {}
    };
}