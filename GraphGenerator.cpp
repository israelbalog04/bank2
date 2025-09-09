#include "GraphGenerator.h"
#include <iostream>

namespace BankSim {

bool GraphGenerator::generatePythonVisualization(const std::string& outputPath) {
    if (!dbManager) return false;
    
    auto waitingTimes = dbManager->getAverageWaitingTimes();
    auto occupationRates = dbManager->getCashierOccupationRates();
    auto satisfactionRates = dbManager->getClientSatisfactionRates();
    
    if (waitingTimes.empty()) {
        std::cerr << "No data found in database" << std::endl;
        return false;
    }
    
    std::ofstream file(outputPath);
    if (!file.is_open()) {
        std::cerr << "Cannot create file: " << outputPath << std::endl;
        return false;
    }
    
    file << "#!/usr/bin/env python3\n";
    file << "import matplotlib.pyplot as plt\n";
    file << "import numpy as np\n\n";
    
    file << "# Bank Simulation Statistics Visualization\n";
    file << "# Generated automatically from C++ simulation data\n\n";
    
    // Data
    file << "# Simulation data\n";
    file << "simulation_runs = list(range(1, " << waitingTimes.size() + 1 << "))\n";
    file << "waiting_times = " << vectorToString(waitingTimes) << "\n";
    file << "occupation_rates = " << vectorToString(occupationRates) << "\n";
    file << "satisfaction_rates = " << vectorToString(satisfactionRates) << "\n\n";
    
    // Create subplots
    file << "# Create figure with subplots\n";
    file << "fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 10))\n";
    file << "fig.suptitle('Bank Simulation Statistics Dashboard', fontsize=16, fontweight='bold')\n\n";
    
    // Waiting times plot
    file << "# Average Waiting Times\n";
    file << "ax1.plot(simulation_runs, waiting_times, 'b-o', linewidth=2, markersize=4)\n";
    file << "ax1.set_title('Average Client Waiting Time')\n";
    file << "ax1.set_xlabel('Simulation Run')\n";
    file << "ax1.set_ylabel('Time (units)')\n";
    file << "ax1.grid(True, alpha=0.3)\n";
    file << "ax1.set_ylim(bottom=0)\n\n";
    
    // Occupation rates plot
    file << "# Cashier Occupation Rates\n";
    file << "ax2.plot(simulation_runs, occupation_rates, 'g-s', linewidth=2, markersize=4)\n";
    file << "ax2.set_title('Cashier Occupation Rate')\n";
    file << "ax2.set_xlabel('Simulation Run')\n";
    file << "ax2.set_ylabel('Occupation Rate (%)')\n";
    file << "ax2.grid(True, alpha=0.3)\n";
    file << "ax2.set_ylim(0, 100)\n\n";
    
    // Satisfaction rates plot
    file << "# Client Satisfaction Rates\n";
    file << "ax3.plot(simulation_runs, satisfaction_rates, 'r-^', linewidth=2, markersize=4)\n";
    file << "ax3.set_title('Client Satisfaction Rate')\n";
    file << "ax3.set_xlabel('Simulation Run')\n";
    file << "ax3.set_ylabel('Satisfaction Rate (%)')\n";
    file << "ax3.grid(True, alpha=0.3)\n";
    file << "ax3.set_ylim(0, 100)\n\n";
    
    // Summary statistics
    file << "# Summary Statistics\n";
    file << "metrics = ['Avg Waiting\\nTime', 'Cashier\\nOccupation', 'Client\\nSatisfaction']\n";
    file << "values = [np.mean(waiting_times), np.mean(occupation_rates), np.mean(satisfaction_rates)]\n";
    file << "colors = ['skyblue', 'lightgreen', 'lightcoral']\n";
    file << "bars = ax4.bar(metrics, values, color=colors, alpha=0.7, edgecolor='black')\n";
    file << "ax4.set_title('Average Performance Metrics')\n";
    file << "ax4.set_ylabel('Value')\n";
    file << "# Add value labels on bars\n";
    file << "for bar, value in zip(bars, values):\n";
    file << "    height = bar.get_height()\n";
    file << "    ax4.text(bar.get_x() + bar.get_width()/2., height + 0.5,\n";
    file << "             f'{value:.2f}', ha='center', va='bottom', fontweight='bold')\n\n";
    
    file << "plt.tight_layout()\n";
    file << "plt.savefig('bank_simulation_dashboard.png', dpi=300, bbox_inches='tight')\n";
    file << "plt.show()\n\n";
    
    file << "print('Dashboard saved as bank_simulation_dashboard.png')\n";
    file << "print(f'Total simulations analyzed: {len(simulation_runs)}')\n";
    file << "print(f'Average waiting time: {np.mean(waiting_times):.2f} time units')\n";
    file << "print(f'Average cashier occupation: {np.mean(occupation_rates):.2f}%')\n";
    file << "print(f'Average client satisfaction: {np.mean(satisfaction_rates):.2f}%')\n";
    
    file.close();
    
    std::cout << "Python visualization script generated: " << outputPath << std::endl;
    std::cout << "Run with: python3 " << outputPath << std::endl;
    
    return true;
}

bool GraphGenerator::generateHTMLDashboard(const std::string& outputPath) {
    if (!dbManager) return false;
    
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) {
        std::cerr << "No simulation data found" << std::endl;
        return false;
    }
    
    std::ofstream file(outputPath);
    if (!file.is_open()) {
        std::cerr << "Cannot create file: " << outputPath << std::endl;
        return false;
    }
    
    file << "<!DOCTYPE html>\n";
    file << "<html lang=\"en\">\n";
    file << "<head>\n";
    file << "    <meta charset=\"UTF-8\">\n";
    file << "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
    file << "    <title>Bank Simulation Dashboard</title>\n";
    file << "    <script src=\"https://cdn.plot.ly/plotly-latest.min.js\"></script>\n";
    file << "    <style>\n";
    file << "        body { font-family: Arial, sans-serif; margin: 20px; background-color: #f5f5f5; }\n";
    file << "        h1 { color: #333; text-align: center; }\n";
    file << "        .dashboard { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }\n";
    file << "        .chart-container { background: white; padding: 20px; border-radius: 8px; box-shadow: 0 2px 4px rgba(0,0,0,0.1); }\n";
    file << "        .stats-table { width: 100%; border-collapse: collapse; margin-top: 20px; }\n";
    file << "        .stats-table th, .stats-table td { border: 1px solid #ddd; padding: 12px; text-align: left; }\n";
    file << "        .stats-table th { background-color: #4CAF50; color: white; }\n";
    file << "        .stats-table tr:nth-child(even) { background-color: #f2f2f2; }\n";
    file << "    </style>\n";
    file << "</head>\n";
    file << "<body>\n";
    file << "    <h1>🏦 Bank Simulation Statistics Dashboard</h1>\n";
    
    // Prepare data for charts
    std::vector<std::string> timestamps;
    std::vector<double> waitingTimes, occupationRates, satisfactionRates;
    std::vector<int> servedClients;
    
    for (const auto& record : records) {
        timestamps.push_back(record.timestamp);
        waitingTimes.push_back(record.averageWaitingTime);
        occupationRates.push_back(record.cashierOccupationRate);
        satisfactionRates.push_back(record.clientSatisfactionRate);
        servedClients.push_back(record.servedClients);
    }
    
    file << "    <div class=\"dashboard\">\n";
    file << "        <div class=\"chart-container\">\n";
    file << "            <div id=\"waitingTimeChart\"></div>\n";
    file << "        </div>\n";
    file << "        <div class=\"chart-container\">\n";
    file << "            <div id=\"occupationChart\"></div>\n";
    file << "        </div>\n";
    file << "        <div class=\"chart-container\">\n";
    file << "            <div id=\"satisfactionChart\"></div>\n";
    file << "        </div>\n";
    file << "        <div class=\"chart-container\">\n";
    file << "            <div id=\"clientsChart\"></div>\n";
    file << "        </div>\n";
    file << "    </div>\n";
    
    // Add summary table
    file << "    <div class=\"chart-container\" style=\"grid-column: 1 / -1; margin-top: 20px;\">\n";
    file << "        <h2>Simulation Records</h2>\n";
    file << "        <table class=\"stats-table\">\n";
    file << "            <tr>\n";
    file << "                <th>Timestamp</th><th>Duration</th><th>Cashiers</th>\n";
    file << "                <th>Total Clients</th><th>Served</th><th>Avg Wait Time</th>\n";
    file << "                <th>Occupation %</th><th>Satisfaction %</th>\n";
    file << "            </tr>\n";
    
    for (const auto& record : records) {
        file << "            <tr>\n";
        file << "                <td>" << record.timestamp << "</td>\n";
        file << "                <td>" << record.duration << "</td>\n";
        file << "                <td>" << record.cashierCount << "</td>\n";
        file << "                <td>" << record.totalClients << "</td>\n";
        file << "                <td>" << record.servedClients << "</td>\n";
        file << "                <td>" << std::fixed << std::setprecision(2) << record.averageWaitingTime << "</td>\n";
        file << "                <td>" << std::fixed << std::setprecision(1) << record.cashierOccupationRate << "</td>\n";
        file << "                <td>" << std::fixed << std::setprecision(1) << record.clientSatisfactionRate << "</td>\n";
        file << "            </tr>\n";
    }
    
    file << "        </table>\n";
    file << "    </div>\n";
    
    // JavaScript for interactive charts
    file << "    <script>\n";
    file << "        // Waiting Time Chart\n";
    file << "        var waitingTrace = {\n";
    file << "            x: [" << records.size() << "],\n";
    file << "            y: " << vectorToString(waitingTimes) << ",\n";
    file << "            type: 'scatter',\n";
    file << "            mode: 'lines+markers',\n";
    file << "            name: 'Average Waiting Time',\n";
    file << "            line: {color: '#1f77b4', width: 3}\n";
    file << "        };\n";
    file << "        Plotly.newPlot('waitingTimeChart', [waitingTrace], {\n";
    file << "            title: 'Average Waiting Time Trend',\n";
    file << "            xaxis: {title: 'Simulation Run'},\n";
    file << "            yaxis: {title: 'Time (units)'}\n";
    file << "        });\n\n";
    
    file << "        // Similar code for other charts...\n";
    file << "    </script>\n";
    file << "</body>\n";
    file << "</html>\n";
    
    file.close();
    
    std::cout << "HTML dashboard generated: " << outputPath << std::endl;
    std::cout << "Open in browser: " << outputPath << std::endl;
    
    return true;
}

bool GraphGenerator::exportToCSV(const std::string& outputPath) {
    if (!dbManager) return false;
    
    auto records = dbManager->getAllSimulationRecords();
    if (records.empty()) {
        std::cerr << "No simulation data found" << std::endl;
        return false;
    }
    
    std::ofstream file(outputPath);
    if (!file.is_open()) {
        std::cerr << "Cannot create file: " << outputPath << std::endl;
        return false;
    }
    
    // CSV Header
    file << "timestamp,duration,cashier_count,total_clients,served_clients,non_served_clients,";
    file << "average_waiting_time,average_service_time,cashier_occupation_rate,client_satisfaction_rate\n";
    
    // Data rows
    for (const auto& record : records) {
        file << record.timestamp << ","
             << record.duration << ","
             << record.cashierCount << ","
             << record.totalClients << ","
             << record.servedClients << ","
             << record.nonServedClients << ","
             << record.averageWaitingTime << ","
             << record.averageServiceTime << ","
             << record.cashierOccupationRate << ","
             << record.clientSatisfactionRate << "\n";
    }
    
    file.close();
    
    std::cout << "CSV data exported: " << outputPath << std::endl;
    return true;
}

std::string GraphGenerator::vectorToString(const std::vector<double>& data) {
    std::stringstream ss;
    ss << "[";
    for (size_t i = 0; i < data.size(); ++i) {
        if (i > 0) ss << ", ";
        ss << std::fixed << std::setprecision(2) << data[i];
    }
    ss << "]";
    return ss.str();
}

std::string GraphGenerator::generatePythonChartCode(const std::string& title, 
                                                   const std::string& ylabel,
                                                   const std::vector<double>& data) {
    std::stringstream code;
    code << "plt.figure(figsize=(10, 6))\n";
    code << "plt.plot(range(1, " << data.size() + 1 << "), " << vectorToString(data) << ", 'o-')\n";
    code << "plt.title('" << title << "')\n";
    code << "plt.xlabel('Simulation Run')\n";
    code << "plt.ylabel('" << ylabel << "')\n";
    code << "plt.grid(True)\n";
    code << "plt.show()\n";
    return code.str();
}

}