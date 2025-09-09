#include "DatabaseManager.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>

namespace BankSim {

DatabaseManager::DatabaseManager(const std::string& databasePath) 
    : db(nullptr), dbPath(databasePath) {
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::initialize() {
    int rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    return createTables();
}

void DatabaseManager::close() {
    if (db) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool DatabaseManager::createTables() {
    std::string createSimulationsTable = R"(
        CREATE TABLE IF NOT EXISTS simulations (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            timestamp TEXT NOT NULL,
            duration INTEGER NOT NULL,
            cashier_count INTEGER NOT NULL,
            total_clients INTEGER NOT NULL,
            served_clients INTEGER NOT NULL,
            non_served_clients INTEGER NOT NULL,
            average_waiting_time REAL NOT NULL,
            average_service_time REAL NOT NULL,
            cashier_occupation_rate REAL NOT NULL,
            client_satisfaction_rate REAL NOT NULL
        )
    )";
    
    std::string createClientsTable = R"(
        CREATE TABLE IF NOT EXISTS clients (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            simulation_id INTEGER NOT NULL,
            client_id INTEGER NOT NULL,
            arrival_time INTEGER NOT NULL,
            service_start_time INTEGER,
            departure_time INTEGER,
            service_time INTEGER NOT NULL,
            operation_type TEXT NOT NULL,
            is_priority BOOLEAN NOT NULL,
            was_served BOOLEAN NOT NULL,
            FOREIGN KEY (simulation_id) REFERENCES simulations (id)
        )
    )";
    
    return executeQuery(createSimulationsTable) && executeQuery(createClientsTable);
}

bool DatabaseManager::executeQuery(const std::string& query) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    
    return true;
}

int DatabaseManager::insertSimulationRecord(const SimulationRecord& record) {
    std::string query = R"(
        INSERT INTO simulations (timestamp, duration, cashier_count, total_clients, 
                               served_clients, non_served_clients, average_waiting_time, 
                               average_service_time, cashier_occupation_rate, client_satisfaction_rate)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    }
    
    std::string timestamp = getCurrentTimestamp();
    sqlite3_bind_text(stmt, 1, timestamp.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, record.duration);
    sqlite3_bind_int(stmt, 3, record.cashierCount);
    sqlite3_bind_int(stmt, 4, record.totalClients);
    sqlite3_bind_int(stmt, 5, record.servedClients);
    sqlite3_bind_int(stmt, 6, record.nonServedClients);
    sqlite3_bind_double(stmt, 7, record.averageWaitingTime);
    sqlite3_bind_double(stmt, 8, record.averageServiceTime);
    sqlite3_bind_double(stmt, 9, record.cashierOccupationRate);
    sqlite3_bind_double(stmt, 10, record.clientSatisfactionRate);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        std::cerr << "Failed to execute statement: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    }
    
    return sqlite3_last_insert_rowid(db);
}

bool DatabaseManager::insertClientRecord(const ClientRecord& record) {
    std::string query = R"(
        INSERT INTO clients (simulation_id, client_id, arrival_time, service_start_time, 
                           departure_time, service_time, operation_type, is_priority, was_served)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
    )";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, record.simulationId);
    sqlite3_bind_int(stmt, 2, record.clientId);
    sqlite3_bind_int(stmt, 3, record.arrivalTime);
    sqlite3_bind_int(stmt, 4, record.serviceStartTime);
    sqlite3_bind_int(stmt, 5, record.departureTime);
    sqlite3_bind_int(stmt, 6, record.serviceTime);
    sqlite3_bind_text(stmt, 7, record.operationType.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 8, record.isPriority ? 1 : 0);
    sqlite3_bind_int(stmt, 9, record.wasServed ? 1 : 0);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return rc == SQLITE_DONE;
}

std::vector<SimulationRecord> DatabaseManager::getAllSimulationRecords() {
    std::vector<SimulationRecord> records;
    std::string query = "SELECT * FROM simulations ORDER BY id DESC";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return records;
    }
    
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        SimulationRecord record;
        record.id = sqlite3_column_int(stmt, 0);
        record.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        record.duration = sqlite3_column_int(stmt, 2);
        record.cashierCount = sqlite3_column_int(stmt, 3);
        record.totalClients = sqlite3_column_int(stmt, 4);
        record.servedClients = sqlite3_column_int(stmt, 5);
        record.nonServedClients = sqlite3_column_int(stmt, 6);
        record.averageWaitingTime = sqlite3_column_double(stmt, 7);
        record.averageServiceTime = sqlite3_column_double(stmt, 8);
        record.cashierOccupationRate = sqlite3_column_double(stmt, 9);
        record.clientSatisfactionRate = sqlite3_column_double(stmt, 10);
        
        records.push_back(record);
    }
    
    sqlite3_finalize(stmt);
    return records;
}

std::vector<double> DatabaseManager::getAverageWaitingTimes() {
    std::vector<double> times;
    std::string query = "SELECT average_waiting_time FROM simulations ORDER BY id";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
            times.push_back(sqlite3_column_double(stmt, 0));
        }
    }
    
    sqlite3_finalize(stmt);
    return times;
}

std::vector<double> DatabaseManager::getCashierOccupationRates() {
    std::vector<double> rates;
    std::string query = "SELECT cashier_occupation_rate FROM simulations ORDER BY id";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
            rates.push_back(sqlite3_column_double(stmt, 0));
        }
    }
    
    sqlite3_finalize(stmt);
    return rates;
}

std::vector<double> DatabaseManager::getClientSatisfactionRates() {
    std::vector<double> rates;
    std::string query = "SELECT client_satisfaction_rate FROM simulations ORDER BY id";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
            rates.push_back(sqlite3_column_double(stmt, 0));
        }
    }
    
    sqlite3_finalize(stmt);
    return rates;
}

std::string DatabaseManager::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string DatabaseManager::getLastError() const {
    return sqlite3_errmsg(db);
}

}