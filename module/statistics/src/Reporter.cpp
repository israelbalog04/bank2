#include "Reporter.h"
#include <sstream>
#include <iomanip>

namespace BankSim {
    
    Reporter::Reporter(ReportFormat fmt, const std::string& path) 
        : format(fmt), outputPath(path) {
    }
    
    std::string Reporter::generateReport(const Statistics& stats) const {
        switch (format) {
            case ReportFormat::CONSOLE:
                return generateConsoleReport(stats);
            case ReportFormat::JSON:
                return generateJsonReport(stats);
            case ReportFormat::CSV:
                return generateCsvReport(stats);
            case ReportFormat::HTML:
                return generateHtmlReport(stats);
            default:
                return generateConsoleReport(stats);
        }
    }
    
    std::string Reporter::generateDetailedReport(const Statistics& stats, 
                                               const std::vector<ClientData>& servedClients,
                                               const std::vector<ClientData>& nonServedClients) const {
        std::stringstream ss;
        ss << generateReport(stats) << "\n\n";
        
        if (format == ReportFormat::CONSOLE) {
            ss << "=== DETAILED CLIENT DATA ===\n";
            ss << "Served Clients (" << servedClients.size() << "):\n";
            for (const auto& client : servedClients) {
                ss << "  Client ID: " << client.id << ", Arrival: " << client.arrivalTime 
                   << ", Service: " << client.serviceTime << ", Priority: " << (client.isPriority ? "VIP" : "Regular") << "\n";
            }
            ss << "\nNon-Served Clients (" << nonServedClients.size() << "):\n";
            for (const auto& client : nonServedClients) {
                ss << "  Client ID: " << client.id << ", Arrival: " << client.arrivalTime 
                   << ", Priority: " << (client.isPriority ? "VIP" : "Regular") << "\n";
            }
        }
        
        return ss.str();
    }
    
    std::string Reporter::generateConsoleReport(const Statistics& stats) const {
        std::stringstream ss;
        ss << "======== BANK SIMULATION REPORT ========\n";
        ss << "Simulation Duration: " << stats.simulationDuration << " time units\n";
        ss << "Total Clients: " << stats.totalClients << "\n";
        ss << "Served Clients: " << stats.servedClients << "\n";
        ss << "Non-Served Clients: " << stats.nonServedClients << "\n";
        ss << "Average Waiting Time: " << formatTime(stats.averageWaitingTime) << "\n";
        ss << "Average Service Time: " << formatTime(stats.averageServiceTime) << "\n";
        ss << "Cashier Occupation Rate: " << formatPercentage(stats.cashierOccupationRate) << "\n";
        ss << "Client Satisfaction Rate: " << formatPercentage(stats.clientSatisfactionRate) << "\n";
        ss << "========================================\n";
        return ss.str();
    }
    
    std::string Reporter::generateJsonReport(const Statistics& stats) const {
        std::stringstream ss;
        ss << "{\n";
        ss << "  \"simulation_duration\": " << stats.simulationDuration << ",\n";
        ss << "  \"total_clients\": " << stats.totalClients << ",\n";
        ss << "  \"served_clients\": " << stats.servedClients << ",\n";
        ss << "  \"non_served_clients\": " << stats.nonServedClients << ",\n";
        ss << "  \"average_waiting_time\": " << formatDouble(stats.averageWaitingTime) << ",\n";
        ss << "  \"average_service_time\": " << formatDouble(stats.averageServiceTime) << ",\n";
        ss << "  \"cashier_occupation_rate\": " << formatDouble(stats.cashierOccupationRate) << ",\n";
        ss << "  \"client_satisfaction_rate\": " << formatDouble(stats.clientSatisfactionRate) << "\n";
        ss << "}\n";
        return ss.str();
    }
    
    std::string Reporter::generateCsvReport(const Statistics& stats) const {
        std::stringstream ss;
        ss << "Metric,Value\n";
        ss << "Simulation Duration," << stats.simulationDuration << "\n";
        ss << "Total Clients," << stats.totalClients << "\n";
        ss << "Served Clients," << stats.servedClients << "\n";
        ss << "Non-Served Clients," << stats.nonServedClients << "\n";
        ss << "Average Waiting Time," << formatDouble(stats.averageWaitingTime) << "\n";
        ss << "Average Service Time," << formatDouble(stats.averageServiceTime) << "\n";
        ss << "Cashier Occupation Rate," << formatDouble(stats.cashierOccupationRate) << "\n";
        ss << "Client Satisfaction Rate," << formatDouble(stats.clientSatisfactionRate) << "\n";
        return ss.str();
    }
    
    std::string Reporter::generateHtmlReport(const Statistics& stats) const {
        std::stringstream ss;
        ss << "<html><head><title>Bank Simulation Report</title></head><body>\n";
        ss << "<h1>Bank Simulation Report</h1>\n";
        ss << "<table border='1'>\n";
        ss << "<tr><th>Metric</th><th>Value</th></tr>\n";
        ss << "<tr><td>Simulation Duration</td><td>" << stats.simulationDuration << "</td></tr>\n";
        ss << "<tr><td>Total Clients</td><td>" << stats.totalClients << "</td></tr>\n";
        ss << "<tr><td>Served Clients</td><td>" << stats.servedClients << "</td></tr>\n";
        ss << "<tr><td>Non-Served Clients</td><td>" << stats.nonServedClients << "</td></tr>\n";
        ss << "<tr><td>Average Waiting Time</td><td>" << formatTime(stats.averageWaitingTime) << "</td></tr>\n";
        ss << "<tr><td>Average Service Time</td><td>" << formatTime(stats.averageServiceTime) << "</td></tr>\n";
        ss << "<tr><td>Cashier Occupation Rate</td><td>" << formatPercentage(stats.cashierOccupationRate) << "</td></tr>\n";
        ss << "<tr><td>Client Satisfaction Rate</td><td>" << formatPercentage(stats.clientSatisfactionRate) << "</td></tr>\n";
        ss << "</table></body></html>\n";
        return ss.str();
    }
    
    bool Reporter::saveReport(const std::string& content) const {
        if (outputPath.empty()) {
            return false;
        }
        
        std::ofstream file(outputPath);
        if (!file.is_open()) {
            return false;
        }
        
        file << content;
        file.close();
        return true;
    }
    
    bool Reporter::saveReport(const Statistics& stats) const {
        return saveReport(generateReport(stats));
    }
    
    std::string Reporter::formatPercentage(double value) const {
        return formatDouble(value) + "%";
    }
    
    std::string Reporter::formatTime(double value) const {
        return formatDouble(value) + " time units";
    }
    
    std::string Reporter::formatDouble(double value, int precision) const {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(precision) << value;
        return ss.str();
    }
}