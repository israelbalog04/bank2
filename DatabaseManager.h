#pragma once
#include <sqlite3.h>
#include <string>
#include <vector>
#include <memory>

namespace BankSim {

struct SimulationRecord {
    int id;
    std::string timestamp;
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

struct ClientRecord {
    int id;
    int simulationId;
    int clientId;
    int arrivalTime;
    int serviceStartTime;
    int departureTime;
    int serviceTime;
    std::string operationType;
    bool isPriority;
    bool wasServed;
};

class DatabaseManager {
private:
    sqlite3* db;
    std::string dbPath;
    
public:
    DatabaseManager(const std::string& databasePath = "bank_simulation.db");
    ~DatabaseManager();
    
    bool initialize();
    void close();
    
    // Simulation records
    int insertSimulationRecord(const SimulationRecord& record);
    std::vector<SimulationRecord> getAllSimulationRecords();
    SimulationRecord getSimulationRecord(int id);
    
    // Client records
    bool insertClientRecord(const ClientRecord& record);
    std::vector<ClientRecord> getClientRecords(int simulationId);
    std::vector<ClientRecord> getAllClientRecords();
    
    // Statistics queries
    std::vector<double> getAverageWaitingTimes();
    std::vector<double> getCashierOccupationRates();
    std::vector<double> getClientSatisfactionRates();
    std::vector<int> getServedClientCounts();
    
    // Utility
    bool tableExists(const std::string& tableName);
    std::string getLastError() const;
    
private:
    bool createTables();
    bool executeQuery(const std::string& query);
    std::string getCurrentTimestamp();
};

}