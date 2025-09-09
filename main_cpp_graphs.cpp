#include "DatabaseManager.h"
#include "CppGraphVisualizer.h"
#include <iostream>

int main() {
    std::cout << "=== Bank Simulation C++ Matplotlib Visualizer ===" << std::endl;
    
    // Initialize database
    BankSim::DatabaseManager dbManager;
    if (!dbManager.initialize()) {
        std::cerr << "❌ Failed to initialize database" << std::endl;
        return 1;
    }
    
    // Check if we have data
    auto records = dbManager.getAllSimulationRecords();
    if (records.empty()) {
        std::cout << "⚠️  No simulation data found. Please run simulations first." << std::endl;
        std::cout << "   Use: ./bank_simulation_db" << std::endl;
        return 1;
    }
    
    std::cout << "📊 Found " << records.size() << " simulation records" << std::endl;
    
    // Create visualizer and generate all graphs
    BankSim::CppGraphVisualizer visualizer(&dbManager);
    visualizer.generateAllGraphs();
    
    std::cout << "\n🎉 Visualization Summary:" << std::endl;
    std::cout << "=========================" << std::endl;
    
    // Display summary statistics
    int totalServed = 0, totalNonServed = 0;
    double avgSatisfaction = 0.0, avgWaitTime = 0.0, avgOccupation = 0.0;
    
    for (const auto& record : records) {
        totalServed += record.servedClients;
        totalNonServed += record.nonServedClients;
        avgSatisfaction += record.clientSatisfactionRate;
        avgWaitTime += record.averageWaitingTime;
        avgOccupation += record.cashierOccupationRate;
    }
    
    avgSatisfaction /= records.size();
    avgWaitTime /= records.size();
    avgOccupation /= records.size();
    
    std::cout << "📈 Generated Visualizations:" << std::endl;
    std::cout << "  • service_distribution_pie.png" << std::endl;
    std::cout << "  • cashier_config_pie.png" << std::endl;
    std::cout << "  • performance_categories_pie.png" << std::endl;
    std::cout << "  • simulation_breakdown_pie.png" << std::endl;
    std::cout << "  • waiting_time_bar.png" << std::endl;
    std::cout << "  • occupation_rate_bar.png" << std::endl;
    std::cout << "  • satisfaction_rate_bar.png" << std::endl;
    std::cout << "  • trend_analysis.png" << std::endl;
    std::cout << "  • complete_dashboard.png" << std::endl;
    
    std::cout << "\n📊 Key Statistics:" << std::endl;
    std::cout << "  • Total clients served: " << totalServed << std::endl;
    std::cout << "  • Total clients lost: " << totalNonServed << std::endl;
    std::cout << "  • Average satisfaction: " << std::fixed << std::setprecision(1) << avgSatisfaction << "%" << std::endl;
    std::cout << "  • Average wait time: " << std::fixed << std::setprecision(2) << avgWaitTime << " units" << std::endl;
    std::cout << "  • Average occupation: " << std::fixed << std::setprecision(1) << avgOccupation << "%" << std::endl;
    
    std::cout << "\n🎯 Recommendations:" << std::endl;
    if (avgSatisfaction >= 95.0) {
        std::cout << "  ✅ Excellent performance! Current configuration is optimal." << std::endl;
    } else if (avgSatisfaction >= 85.0) {
        std::cout << "  🔶 Good performance. Consider minor optimizations." << std::endl;
    } else {
        std::cout << "  ❌ Performance needs improvement. Consider adding more cashiers." << std::endl;
    }
    
    if (avgOccupation > 95.0) {
        std::cout << "  ⚠️  High cashier utilization. Consider peak hour staffing." << std::endl;
    } else if (avgOccupation < 70.0) {
        std::cout << "  💡 Low cashier utilization. May reduce staff during off-peak hours." << std::endl;
    }
    
    std::cout << "\n📸 Open the generated PNG files to view the visualizations!" << std::endl;
    
    return 0;
}