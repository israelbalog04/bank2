#include "CppGraphVisualizer.h"
#include <iostream>
#include <algorithm>
#include <numeric>

namespace BankSim {

void CppGraphVisualizer::generateAllGraphs() {
    std::cout << "🎨 Generating C++ Matplotlib Visualizations..." << std::endl;
    
    // Generate pie charts
    generatePieCharts();
    
    // Generate bar charts  
    generateBarCharts();
    
    // Generate line charts
    generateLineCharts();
    
    // Generate comprehensive dashboard
    generateDashboard();
    
    std::cout << "✅ All C++ visualizations generated successfully!" << std::endl;
}

void CppGraphVisualizer::generatePieCharts() {
    std::cout << "Creating pie charts..." << std::endl;
    
    // Service Distribution Pie
    generateServiceDistributionPie();
    
    // Cashier Configuration Pie
    generateCashierConfigurationPie();
    
    // Performance Category Pie
    generatePerformanceCategoryPie();
    
    // Simulation Breakdown Pie
    generateSimulationBreakdownPie();
}

void CppGraphVisualizer::generateServiceDistributionPie() {
    auto records = getSimulationData();
    if (records.empty()) return;
    
    int totalServed = 0, totalNonServed = 0;
    for (const auto& record : records) {
        totalServed += record.servedClients;
        totalNonServed += record.nonServedClients;
    }
    
    plt::figure(8, 6);
    plt::pie({static_cast<double>(totalServed), static_cast<double>(totalNonServed)}, 
             {"Served Clients", "Non-Served Clients"});
    plt::title("Client Service Distribution");
    plt::save("service_distribution_pie.png");
    plt::clf();
    
    std::cout << "✓ Service distribution pie chart saved" << std::endl;
}

void CppGraphVisualizer::generateCashierConfigurationPie() {
    auto cashierCounts = getCashierConfigCounts();
    
    std::vector<double> values;
    std::vector<std::string> labels;
    
    for (const auto& pair : cashierCounts) {
        labels.push_back(std::to_string(pair.first) + " Cashiers");
        values.push_back(static_cast<double>(pair.second));
    }
    
    plt::figure(8, 6);
    plt::pie(values, labels);
    plt::title("Distribution of Cashier Configurations");
    plt::save("cashier_config_pie.png");
    plt::clf();
    
    std::cout << "✓ Cashier configuration pie chart saved" << std::endl;
}

void CppGraphVisualizer::generatePerformanceCategoryPie() {
    auto categories = getPerformanceCategories();
    
    std::vector<double> values = {
        static_cast<double>(categories[0]), // Excellent
        static_cast<double>(categories[1]), // Good  
        static_cast<double>(categories[2])  // Poor
    };
    
    std::vector<std::string> labels = {
        "Excellent (≥95%)", 
        "Good (80-94%)", 
        "Poor (<80%)"
    };
    
    plt::figure(8, 6);
    plt::pie(values, labels);
    plt::title("Performance Categories Distribution");
    plt::save("performance_categories_pie.png");
    plt::clf();
    
    std::cout << "✓ Performance categories pie chart saved" << std::endl;
}

void CppGraphVisualizer::generateSimulationBreakdownPie() {
    auto records = getSimulationData();
    
    std::vector<double> values;
    std::vector<std::string> labels;
    
    for (const auto& record : records) {
        labels.push_back("Sim " + std::to_string(record.id));
        values.push_back(static_cast<double>(record.servedClients));
    }
    
    plt::figure(10, 8);
    plt::pie(values, labels);
    plt::title("Clients Served by Simulation");
    plt::save("simulation_breakdown_pie.png");
    plt::clf();
    
    std::cout << "✓ Simulation breakdown pie chart saved" << std::endl;
}

void CppGraphVisualizer::generateBarCharts() {
    std::cout << "Creating bar charts..." << std::endl;
    
    generateWaitingTimeBar();
    generateOccupationRateBar();
    generateSatisfactionRateBar();
}

void CppGraphVisualizer::generateWaitingTimeBar() {
    auto records = getSimulationData();
    
    std::vector<std::string> labels;
    std::vector<double> waitTimes;
    
    for (const auto& record : records) {
        labels.push_back("Sim " + std::to_string(record.id));
        waitTimes.push_back(record.averageWaitingTime);
    }
    
    plt::figure(12, 6);
    plt::bar(labels, waitTimes, "skyblue");
    plt::xlabel("Simulation");
    plt::ylabel("Average Waiting Time (units)");
    plt::title("Average Client Waiting Time by Simulation");
    plt::grid(true);
    plt::save("waiting_time_bar.png");
    plt::clf();
    
    std::cout << "✓ Waiting time bar chart saved" << std::endl;
}

void CppGraphVisualizer::generateOccupationRateBar() {
    auto records = getSimulationData();
    
    std::vector<std::string> labels;
    std::vector<double> occupationRates;
    
    for (const auto& record : records) {
        labels.push_back("Sim " + std::to_string(record.id));
        occupationRates.push_back(record.cashierOccupationRate);
    }
    
    plt::figure(12, 6);
    plt::bar(labels, occupationRates, "lightgreen");
    plt::xlabel("Simulation");
    plt::ylabel("Cashier Occupation Rate (%)");
    plt::title("Cashier Occupation Rate by Simulation");
    plt::grid(true);
    plt::save("occupation_rate_bar.png");
    plt::clf();
    
    std::cout << "✓ Occupation rate bar chart saved" << std::endl;
}

void CppGraphVisualizer::generateSatisfactionRateBar() {
    auto records = getSimulationData();
    
    std::vector<std::string> labels;
    std::vector<double> satisfactionRates;
    
    for (const auto& record : records) {
        labels.push_back("Sim " + std::to_string(record.id));
        satisfactionRates.push_back(record.clientSatisfactionRate);
    }
    
    plt::figure(12, 6);
    plt::bar(labels, satisfactionRates, "lightcoral");
    plt::xlabel("Simulation");
    plt::ylabel("Client Satisfaction Rate (%)");
    plt::title("Client Satisfaction Rate by Simulation");
    plt::grid(true);
    plt::save("satisfaction_rate_bar.png");
    plt::clf();
    
    std::cout << "✓ Satisfaction rate bar chart saved" << std::endl;
}

void CppGraphVisualizer::generateLineCharts() {
    std::cout << "Creating line charts..." << std::endl;
    generateTrendLines();
}

void CppGraphVisualizer::generateTrendLines() {
    auto records = getSimulationData();
    
    std::vector<double> simIds, waitTimes, occupationRates, satisfactionRates;
    
    for (const auto& record : records) {
        simIds.push_back(static_cast<double>(record.id));
        waitTimes.push_back(record.averageWaitingTime);
        occupationRates.push_back(record.cashierOccupationRate);
        satisfactionRates.push_back(record.clientSatisfactionRate);
    }
    
    plt::figure(15, 10);
    
    // Subplot 1: Waiting Time Trend
    plt::subplot(2, 2, 1);
    plt::plot(simIds, waitTimes, "b-o");
    plt::xlabel("Simulation ID");
    plt::ylabel("Avg Waiting Time");
    plt::title("Waiting Time Trend");
    plt::grid(true);
    
    // Subplot 2: Occupation Rate Trend
    plt::subplot(2, 2, 2);
    plt::plot(simIds, occupationRates, "g-s");
    plt::xlabel("Simulation ID");
    plt::ylabel("Occupation Rate (%)");
    plt::title("Cashier Occupation Trend");
    plt::grid(true);
    
    // Subplot 3: Satisfaction Rate Trend
    plt::subplot(2, 2, 3);
    plt::plot(simIds, satisfactionRates, "r-^");
    plt::xlabel("Simulation ID");
    plt::ylabel("Satisfaction Rate (%)");
    plt::title("Client Satisfaction Trend");
    plt::grid(true);
    
    // Subplot 4: Combined metrics (normalized)
    plt::subplot(2, 2, 4);
    
    // Normalize all metrics to 0-100 scale for comparison
    std::vector<double> normalizedWait, normalizedOccup, normalizedSat;
    double maxWait = *std::max_element(waitTimes.begin(), waitTimes.end());
    
    for (size_t i = 0; i < waitTimes.size(); ++i) {
        normalizedWait.push_back((waitTimes[i] / maxWait) * 100.0);
        normalizedOccup.push_back(occupationRates[i]);
        normalizedSat.push_back(satisfactionRates[i]);
    }
    
    plt::plot(simIds, normalizedWait, "b-");
    plt::plot(simIds, normalizedOccup, "g-");
    plt::plot(simIds, normalizedSat, "r-");
    plt::xlabel("Simulation ID");
    plt::ylabel("Normalized Value (%)");
    plt::title("All Metrics Comparison");
    plt::grid(true);
    plt::legend();
    
    plt::suptitle("Bank Simulation Trends Analysis");
    plt::tight_layout();
    plt::save("trend_analysis.png");
    plt::clf();
    
    std::cout << "✓ Trend analysis charts saved" << std::endl;
}

void CppGraphVisualizer::generateDashboard() {
    std::cout << "Creating comprehensive dashboard..." << std::endl;
    
    auto records = getSimulationData();
    
    // Create 2x3 subplot layout
    plt::figure(20, 15);
    
    // 1. Service Distribution Pie
    plt::subplot(2, 3, 1);
    int totalServed = 0, totalNonServed = 0;
    for (const auto& record : records) {
        totalServed += record.servedClients;
        totalNonServed += record.nonServedClients;
    }
    plt::pie({static_cast<double>(totalServed), static_cast<double>(totalNonServed)}, 
             {"Served", "Non-Served"});
    plt::title("Service Distribution");
    
    // 2. Waiting Time Bar
    plt::subplot(2, 3, 2);
    std::vector<std::string> simLabels;
    std::vector<double> waitTimes;
    for (const auto& record : records) {
        simLabels.push_back("S" + std::to_string(record.id));
        waitTimes.push_back(record.averageWaitingTime);
    }
    plt::bar(simLabels, waitTimes, "skyblue");
    plt::xlabel("Simulation");
    plt::ylabel("Wait Time");
    plt::title("Average Waiting Time");
    
    // 3. Satisfaction Rate Line
    plt::subplot(2, 3, 3);
    std::vector<double> simIds, satisfactionRates;
    for (const auto& record : records) {
        simIds.push_back(static_cast<double>(record.id));
        satisfactionRates.push_back(record.clientSatisfactionRate);
    }
    plt::plot(simIds, satisfactionRates, "ro-");
    plt::xlabel("Simulation");
    plt::ylabel("Satisfaction (%)");
    plt::title("Client Satisfaction");
    plt::grid(true);
    
    // 4. Cashier Configuration Pie
    plt::subplot(2, 3, 4);
    auto cashierCounts = getCashierConfigCounts();
    std::vector<double> configValues;
    std::vector<std::string> configLabels;
    for (const auto& pair : cashierCounts) {
        configLabels.push_back(std::to_string(pair.first) + "C");
        configValues.push_back(static_cast<double>(pair.second));
    }
    plt::pie(configValues, configLabels);
    plt::title("Cashier Configs");
    
    // 5. Occupation Rate Bar
    plt::subplot(2, 3, 5);
    std::vector<double> occupationRates;
    for (const auto& record : records) {
        occupationRates.push_back(record.cashierOccupationRate);
    }
    plt::bar(simLabels, occupationRates, "lightgreen");
    plt::xlabel("Simulation");
    plt::ylabel("Occupation (%)");
    plt::title("Cashier Occupation");
    
    // 6. Performance Categories
    plt::subplot(2, 3, 6);
    auto categories = getPerformanceCategories();
    std::vector<double> perfValues = {
        static_cast<double>(categories[0]), 
        static_cast<double>(categories[1]), 
        static_cast<double>(categories[2])
    };
    std::vector<std::string> perfLabels = {"Excellent", "Good", "Poor"};
    plt::pie(perfValues, perfLabels);
    plt::title("Performance Categories");
    
    plt::suptitle("Bank Simulation Complete Dashboard");
    plt::tight_layout();
    plt::save("complete_dashboard.png", 300);
    plt::clf();
    
    std::cout << "✓ Complete dashboard saved" << std::endl;
}

// Helper methods
std::vector<SimulationRecord> CppGraphVisualizer::getSimulationData() {
    if (!dbManager) return {};
    return dbManager->getAllSimulationRecords();
}

std::map<int, int> CppGraphVisualizer::getCashierConfigCounts() {
    auto records = getSimulationData();
    std::map<int, int> counts;
    
    for (const auto& record : records) {
        counts[record.cashierCount]++;
    }
    
    return counts;
}

std::vector<int> CppGraphVisualizer::getPerformanceCategories() {
    auto records = getSimulationData();
    int excellent = 0, good = 0, poor = 0;
    
    for (const auto& record : records) {
        if (record.clientSatisfactionRate >= 95.0) excellent++;
        else if (record.clientSatisfactionRate >= 80.0) good++;
        else poor++;
    }
    
    return {excellent, good, poor};
}

}