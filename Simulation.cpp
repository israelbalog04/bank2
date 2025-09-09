#include "Simulation.h"
#include <iostream>
#include <sstream>

namespace BankSim {

Simulation::Simulation(std::unique_ptr<SimulationEntry> entry, bool useDatabase)
    : simulationEntry(std::move(entry)) {
    
    int cashierCount = simulationEntry->getCashierCount();
    bank = std::make_unique<Bank>(cashierCount);
    statisticManager = std::make_unique<StatisticManager>();
    
    if (useDatabase) {
        dbManager = std::make_unique<DatabaseManager>();
        if (!dbManager->initialize()) {
            std::cerr << "Warning: Failed to initialize database" << std::endl;
            dbManager.reset();
        }
    }
}

void Simulation::simulate() {
    int simulationDuration = simulationEntry->getSimulationDuration();
    int clientArrivalInterval = simulationEntry->getClientArrivalInterval();
    
    for (int currentSystemTime = 0; currentSystemTime <= simulationDuration; currentSystemTime++) {
        
        statisticManager->simulationDurationRecord();
        SimulationUtility::printBankStat(currentSystemTime, bank.get());
        
        updateBank(currentSystemTime);
        
        bool newClientArrival = this->newClientArrival(clientArrivalInterval, currentSystemTime);
        if (newClientArrival) {
            int serviceTime = generateRandomServiceTime();
            auto operation = SimulationUtility::getRandomOperation(serviceTime);
            
            std::unique_ptr<AbstractClient> client;
            double priorityClientRate = simulationEntry->getPriorityClientRate();
            if (SimulationUtility::isPriorityClient(priorityClientRate)) {
                client = std::make_unique<VIPClient>(currentSystemTime, std::move(operation), 
                                                   simulationEntry->getClientPatienceTime());
            } else {
                client = std::make_unique<Client>(currentSystemTime, std::move(operation), 
                                                simulationEntry->getClientPatienceTime());
            }
            
            Cashier* freeCashier = bank->getFreeCashier();
            if (freeCashier == nullptr) {
                SimulationUtility::printClientArrival(currentSystemTime, false);
                Queue* queue = bank->getQueue();
                queue->addQueueLast(std::move(client));
            } else {
                SimulationUtility::printClientArrival(currentSystemTime, true);
                serveClient(currentSystemTime, freeCashier, std::move(client));
            }
        }
    }
    
    // Save to database if enabled
    if (dbManager) {
        saveToDatabase();
        std::cout << "Results saved to database!" << std::endl;
    }
}

void Simulation::updateBank(int currentSystemTime) {
    auto cashiers = bank->getCashiers();
    Queue* queue = bank->getQueue();
    
    for (Cashier* cashier : cashiers) {
        
        if (!cashier->isFree()) {
            statisticManager->cashierOccupationRecord();
        }
        
        cashier->work();
        
        if (cashier->serviceFinished()) {
            // Leaving client
            AbstractClient* leavingClient = cashier->getServingClient();
            leavingClient->setDepartureTime(currentSystemTime);
            SimulationUtility::printClientDeparture(currentSystemTime);
            
            // Convert raw pointer to unique_ptr for statistics
            // Note: This is a simplified approach - in a real implementation we'd manage ownership better
            auto clientPtr = std::unique_ptr<AbstractClient>(leavingClient);
            statisticManager->registerServedClient(std::move(clientPtr));
            
            cashier->setServingClient(nullptr);
            
            // Serve a client in the queue
            if (!queue->isEmpty()) {
                std::unique_ptr<AbstractClient> nextClient;
                
                AbstractClient* priorityClient = queue->findPriorityClient();
                if (priorityClient == nullptr) {
                    nextClient = queue->getQueueFirst();
                } else {
                    nextClient = queue->removePriorityClient(priorityClient);
                }
                
                if (nextClient) {
                    serveClient(currentSystemTime, cashier, std::move(nextClient));
                }
            }
        }
    }
    
    // Leaving impatient clients
    queue->updateClientPatience();
    auto impatientClients = queue->removeImpatientClients();
    for (auto& client : impatientClients) {
        client->setDepartureTime(currentSystemTime);
        statisticManager->registerNonServedClient(std::move(client));
        SimulationUtility::printClientDepartureWithoutBeingServed(currentSystemTime);
    }
}

void Simulation::serveClient(int currentSystemTime, Cashier* cashier, std::unique_ptr<AbstractClient> client) {
    client->setServiceStartTime(currentSystemTime);
    AbstractOperation* operation = client->getOperation();
    int serviceTime = operation->getServiceTime();
    
    // Store raw pointer in cashier (simplified ownership model)
    cashier->serve(client.release());
    SimulationUtility::printServiceTimeTrace(currentSystemTime, serviceTime);
}

int Simulation::generateRandomServiceTime() {
    int minServiceTime = simulationEntry->getMinServiceTime();
    int maxServiceTime = simulationEntry->getMaxServiceTime();
    return SimulationUtility::getRandomNumber(minServiceTime, maxServiceTime);
}

bool Simulation::newClientArrival(int clientArrivalInterval, int simIter) {
    return simIter % clientArrivalInterval == 0;
}

std::string Simulation::simulationResults() {
    std::stringstream results;
    results << "########## Simulation results : #####################\n";
    results << "Simulation Duration : " << simulationEntry->getSimulationDuration() << "\n";
    results << "Served client count : " << statisticManager->servedClientCount() << "\n";
    results << "Average client waiting time : " << statisticManager->calculateAverageClientWaitingTime() << " \n";
    results << "Average client service time : " << statisticManager->calculateAverageClientServiceTime() << " \n";
    results << "Cashier occupation rate : " << statisticManager->calculateAverageCashierOccupationRate(simulationEntry->getCashierCount()) << " % \n";
    results << "Non-Served client count : " << statisticManager->nonServedClientCount() << "\n";
    results << "Client satisfaction rate : " << statisticManager->calculateClientSatisfactionRate() << " %";
    return results.str();
}

void Simulation::saveToDatabase() {
    if (!dbManager) return;
    
    // Get statistics
    auto stats = statisticManager->getStatistics(simulationEntry->getCashierCount());
    
    // Create simulation record
    SimulationRecord simRecord;
    simRecord.duration = stats.duration;
    simRecord.cashierCount = stats.cashierCount;
    simRecord.totalClients = stats.totalClients;
    simRecord.servedClients = stats.servedClients;
    simRecord.nonServedClients = stats.nonServedClients;
    simRecord.averageWaitingTime = stats.averageWaitingTime;
    simRecord.averageServiceTime = stats.averageServiceTime;
    simRecord.cashierOccupationRate = stats.cashierOccupationRate;
    simRecord.clientSatisfactionRate = stats.clientSatisfactionRate;
    
    // Insert simulation record
    int simulationId = dbManager->insertSimulationRecord(simRecord);
    if (simulationId == -1) {
        std::cerr << "Failed to save simulation record" << std::endl;
        return;
    }
    
    statisticManager->setCurrentSimulationId(simulationId);
    
    // Save served clients
    for (const auto& client : statisticManager->getServedClients()) {
        ClientRecord clientRecord;
        clientRecord.simulationId = simulationId;
        clientRecord.clientId = 0; // We don't have client IDs in current implementation
        clientRecord.arrivalTime = client->getArrivalTime();
        clientRecord.serviceStartTime = client->getServiceStartTime();
        clientRecord.departureTime = client->getDepartureTime();
        clientRecord.serviceTime = client->getOperation()->getServiceTime();
        clientRecord.operationType = client->getOperation()->getType();
        clientRecord.isPriority = client->isPriority();
        clientRecord.wasServed = true;
        
        if (!dbManager->insertClientRecord(clientRecord)) {
            std::cerr << "Failed to save served client record" << std::endl;
        }
    }
    
    // Save non-served clients
    for (const auto& client : statisticManager->getNonServedClients()) {
        ClientRecord clientRecord;
        clientRecord.simulationId = simulationId;
        clientRecord.clientId = 0; // We don't have client IDs in current implementation
        clientRecord.arrivalTime = client->getArrivalTime();
        clientRecord.serviceStartTime = -1;
        clientRecord.departureTime = client->getDepartureTime();
        clientRecord.serviceTime = client->getOperation()->getServiceTime();
        clientRecord.operationType = client->getOperation()->getType();
        clientRecord.isPriority = client->isPriority();
        clientRecord.wasServed = false;
        
        if (!dbManager->insertClientRecord(clientRecord)) {
            std::cerr << "Failed to save non-served client record" << std::endl;
        }
    }
}

}