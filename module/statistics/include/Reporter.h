#pragma once

#include "DataStructures.h"
#include <string>
#include <fstream>

namespace BankSim {
    
    enum class ReportFormat {
        CONSOLE,
        JSON,
        CSV,
        HTML
    };
    
    class Reporter {
    private:
        ReportFormat format;
        std::string outputPath;
        
    public:
        Reporter(ReportFormat fmt = ReportFormat::CONSOLE, const std::string& path = "");
        virtual ~Reporter() = default;
        
        // Report generation
        std::string generateReport(const Statistics& stats) const;
        std::string generateDetailedReport(const Statistics& stats, 
                                         const std::vector<ClientData>& servedClients,
                                         const std::vector<ClientData>& nonServedClients) const;
        
        // Format-specific generators
        std::string generateConsoleReport(const Statistics& stats) const;
        std::string generateJsonReport(const Statistics& stats) const;
        std::string generateCsvReport(const Statistics& stats) const;
        std::string generateHtmlReport(const Statistics& stats) const;
        
        // File output
        bool saveReport(const std::string& content) const;
        bool saveReport(const Statistics& stats) const;
        
        // Configuration
        void setFormat(ReportFormat fmt) { format = fmt; }
        void setOutputPath(const std::string& path) { outputPath = path; }
        
        ReportFormat getFormat() const { return format; }
        const std::string& getOutputPath() const { return outputPath; }
        
    private:
        std::string formatPercentage(double value) const;
        std::string formatTime(double value) const;
        std::string formatDouble(double value, int precision = 2) const;
    };
}