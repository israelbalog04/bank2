#pragma once
#include "DatabaseManager.h"
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include <map>

namespace BankSim {

struct PieSlice {
    std::string label;
    double value;
    double percentage;
    char symbol;
};

class PieChartGenerator {
private:
    DatabaseManager* dbManager;
    
public:
    PieChartGenerator(DatabaseManager* db) : dbManager(db) {}
    
    // Generate ASCII pie charts
    void generatePieCharts();
    
    // Generate specific pie charts
    void generateCashierConfigPieChart();
    void generateServiceDistributionPieChart();
    void generatePerformancePieChart();
    void generateSimulationBreakdownPieChart();
    
private:
    void printPieChart(const std::vector<PieSlice>& slices, const std::string& title);
    void calculatePercentages(std::vector<PieSlice>& slices);
    std::string createBar(double percentage, int width = 30);
};