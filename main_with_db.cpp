#include "Simulation.h"
#include "GraphGenerator.h"
#include <iostream>
#include <chrono>
#include <thread>

int main() {
    std::cout << "=== Bank Simulation C++ with Database & Visualization ===" << std::endl;

    // Run multiple simulations with different parameters
    std::vector<std::tuple<int, int, int, double>> configurations = {
        {1000, 2, 5, 0.05},   // 2 cashiers, low priority rate
        {1000, 3, 5, 0.10},   // 3 cashiers, normal priority rate
        {1000, 4, 5, 0.15},   // 4 cashiers, high priority rate
        {2000, 3, 4, 0.10},   // Longer simulation, faster arrival
        {2000, 3, 6, 0.10}    // Longer simulation, slower arrival
    };
    
    for (size_t i = 0; i < configurations.size(); ++i) {
        auto [duration, cashiers, interval, priorityRate] = configurations[i];
        
        std::cout << "\n--- Running Simulation " << (i+1) << "/" << configurations.size() << " ---" << std::endl;
        std::cout << "Duration: " << duration << ", Cashiers: " << cashiers 
                  << ", Interval: " << interval << ", Priority Rate: " << (priorityRate*100) << "%" << std::endl;
        
        // Create simulation entry
        auto simulationEntry = std::make_unique<BankSim::SimulationEntry>(
            duration,           // duration
            cashiers,          // cashier count
            10,                // min service time
            20,                // max service time
            interval,          // client arrival interval
            priorityRate,      // priority client rate
            7                  // client patience time
        );

        // Run simulation with database enabled
        BankSim::Simulation simulation(std::move(simulationEntry), true);
        simulation.simulate();
        
        std::cout << simulation.simulationResults() << std::endl;
        
        // Small delay between simulations
        if (i < configurations.size() - 1) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
    
    std::cout << "\n=== Generating Visualizations ===" << std::endl;
    
    // Create database manager for visualization
    BankSim::DatabaseManager dbManager;
    if (!dbManager.initialize()) {
        std::cerr << "Failed to initialize database for visualization" << std::endl;
        return 1;
    }
    
    // Generate visualizations
    BankSim::GraphGenerator generator(&dbManager);
    
    // Generate Python visualization script
    if (generator.generatePythonVisualization("visualize_bank_stats.py")) {
        std::cout << "✓ Python visualization script created" << std::endl;
    }
    
    // Generate HTML dashboard
    if (generator.generateHTMLDashboard("bank_dashboard.html")) {
        std::cout << "✓ HTML dashboard created" << std::endl;
    }
    
    // Export to CSV
    if (generator.exportToCSV("simulation_results.csv")) {
        std::cout << "✓ CSV data exported" << std::endl;
    }
    
    std::cout << "\n=== Visualization Files Created ===" << std::endl;
    std::cout << "1. visualize_bank_stats.py - Python script with matplotlib charts" << std::endl;
    std::cout << "2. bank_dashboard.html - Interactive HTML dashboard" << std::endl;
    std::cout << "3. simulation_results.csv - Raw data for external analysis" << std::endl;
    std::cout << "4. bank_simulation.db - SQLite database with all results" << std::endl;
    
    std::cout << "\n=== Usage Instructions ===" << std::endl;
    std::cout << "• To view Python charts: python3 visualize_bank_stats.py" << std::endl;
    std::cout << "• To view HTML dashboard: open bank_dashboard.html in browser" << std::endl;
    std::cout << "• To analyze data: import simulation_results.csv in Excel/R/Python" << std::endl;
    
    return 0;
}