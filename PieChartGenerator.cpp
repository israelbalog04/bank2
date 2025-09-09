#include "PieChartGenerator.h"
#include <algorithm>
#include <numeric>
#include <sstream>

namespace BankSim {

void PieChartGenerator::generatePieCharts() {
    if (!dbManager) {
        std::cerr << "Database manager not available" << std::endl;
        return;
    }
    
    std::cout << "🥧 BANK SIMULATION PIE CHARTS (C++ Version)" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    generateCashierConfigPieChart();
    generateServiceDistributionPieChart();
    generatePerformancePieChart();
    generateSimulationBreakdownPieChart();
}

void PieChartGenerator::generateCashierConfigPieChart() {
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) return;
    
    std::map<int, int> cashierCounts;
    for (const auto& record : records) {
        cashierCounts[record.cashierCount]++;
    }
    
    std::vector<PieSlice> slices;
    char symbols[] = {'●', '◆', '▲', '♦', '★'};
    int symbolIndex = 0;
    
    for (const auto& pair : cashierCounts) {
        PieSlice slice;
        slice.label = std::to_string(pair.first) + " Cashiers";
        slice.value = pair.second;
        slice.symbol = symbols[symbolIndex % 5];
        symbolIndex++;
        slices.push_back(slice);
    }
    
    calculatePercentages(slices);
    printPieChart(slices, "Distribution of Cashier Configurations");
}

void PieChartGenerator::generateServiceDistributionPieChart() {
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) return;
    
    int totalServed = 0, totalNonServed = 0;
    for (const auto& record : records) {
        totalServed += record.servedClients;
        totalNonServed += record.nonServedClients;
    }
    
    std::vector<PieSlice> slices = {
        {"Served Clients", static_cast<double>(totalServed), 0.0, '●'},
        {"Non-Served Clients", static_cast<double>(totalNonServed), 0.0, '◆'}
    };
    
    calculatePercentages(slices);
    printPieChart(slices, "Overall Client Service Distribution");
}

void PieChartGenerator::generatePerformancePieChart() {
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) return;
    
    int excellent = 0, good = 0, poor = 0;
    for (const auto& record : records) {
        if (record.clientSatisfactionRate >= 95.0) excellent++;
        else if (record.clientSatisfactionRate >= 80.0) good++;
        else poor++;
    }
    
    std::vector<PieSlice> slices = {
        {"Excellent (≥95%)", static_cast<double>(excellent), 0.0, '●'},
        {"Good (80-94%)", static_cast<double>(good), 0.0, '◆'},
        {"Poor (<80%)", static_cast<double>(poor), 0.0, '▲'}
    };
    
    calculatePercentages(slices);
    printPieChart(slices, "Performance Categories Distribution");
}

void PieChartGenerator::generateSimulationBreakdownPieChart() {
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) return;
    
    std::vector<PieSlice> slices;
    char symbols[] = {'●', '◆', '▲', '♦', '★'};
    
    for (size_t i = 0; i < records.size(); ++i) {
        PieSlice slice;
        slice.label = "Simulation " + std::to_string(records[i].id);
        slice.value = static_cast<double>(records[i].servedClients);
        slice.symbol = symbols[i % 5];
        slices.push_back(slice);
    }
    
    calculatePercentages(slices);
    printPieChart(slices, "Clients Served by Simulation");
}

void PieChartGenerator::calculatePercentages(std::vector<PieSlice>& slices) {
    double total = 0.0;
    for (const auto& slice : slices) {
        total += slice.value;
    }
    
    for (auto& slice : slices) {
        slice.percentage = total > 0 ? (slice.value / total) * 100.0 : 0.0;
    }
}

void PieChartGenerator::printPieChart(const std::vector<PieSlice>& slices, const std::string& title) {
    std::cout << "\n" << title << std::endl;
    std::cout << std::string(title.length(), '=') << std::endl;
    
    if (slices.empty()) {
        std::cout << "No data available" << std::endl;
        return;
    }
    
    std::cout << "\n   ASCII Pie Chart Representation:" << std::endl;
    std::cout << "   " << std::string(40, '─') << std::endl;
    
    double total = 0.0;
    for (const auto& slice : slices) {
        total += slice.value;
    }
    
    for (const auto& slice : slices) {
        std::string bar = createBar(slice.percentage);
        std::cout << "   " << slice.symbol << " " << std::left << std::setw(15) << slice.label
                  << " |" << bar << "| " << std::right << std::setw(5) << std::fixed 
                  << std::setprecision(1) << slice.percentage << "% (" 
                  << static_cast<int>(slice.value) << ")" << std::endl;
    }
    
    std::cout << "   " << std::string(40, '─') << std::endl;
    std::cout << "   Total: " << static_cast<int>(total) << std::endl;
}

std::string PieChartGenerator::createBar(double percentage, int width) {
    int filledWidth = static_cast<int>((percentage / 100.0) * width);
    std::string bar = std::string(filledWidth, '█') + std::string(width - filledWidth, '░');
    return bar;
}

}