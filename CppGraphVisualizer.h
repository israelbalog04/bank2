#pragma once
#include "DatabaseManager.h"
#include "MatplotlibCpp.h"
#include <vector>
#include <string>
#include <map>

namespace BankSim {

class CppGraphVisualizer {
private:
    DatabaseManager* dbManager;
    
public:
    CppGraphVisualizer(DatabaseManager* db) : dbManager(db) {}
    
    // Generate all visualizations
    void generateAllGraphs();
    
    // Individual graph types
    void generatePieCharts();
    void generateBarCharts();
    void generateLineCharts();
    void generateDashboard();
    
    // Specific charts
    void generateServiceDistributionPie();
    void generateCashierConfigurationPie();
    void generatePerformanceCategoryPie();
    void generateSimulationBreakdownPie();
    
    void generateWaitingTimeBar();
    void generateOccupationRateBar();
    void generateSatisfactionRateBar();
    
    void generateTrendLines();
    void generateComparisonCharts();
    
private:
    // Helper methods
    std::vector<SimulationRecord> getSimulationData();
    std::map<int, int> getCashierConfigCounts();
    std::vector<int> getPerformanceCategories();
    
    // Color palettes
    std::vector<std::string> getColors(int count);
    std::string formatPercentage(double value);
};