#pragma once
#include "DatabaseManager.h"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

namespace BankSim {

class GraphGenerator {
private:
    DatabaseManager* dbManager;
    
public:
    GraphGenerator(DatabaseManager* db) : dbManager(db) {}
    
    // Generate Python script for visualization
    bool generatePythonVisualization(const std::string& outputPath = "visualize_stats.py");
    
    // Generate HTML dashboard
    bool generateHTMLDashboard(const std::string& outputPath = "dashboard.html");
    
    // Generate CSV for external tools
    bool exportToCSV(const std::string& outputPath = "simulation_data.csv");
    
    // Generate individual chart scripts
    bool generateWaitingTimeChart(const std::string& outputPath = "waiting_times.py");
    bool generateOccupationRateChart(const std::string& outputPath = "occupation_rates.py");
    bool generateSatisfactionRateChart(const std::string& outputPath = "satisfaction_rates.py");
    
private:
    std::string generatePythonChartCode(const std::string& title, 
                                       const std::string& ylabel,
                                       const std::vector<double>& data);
    std::string vectorToString(const std::vector<double>& data);
};

}