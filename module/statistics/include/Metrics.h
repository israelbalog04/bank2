#pragma once

#include <vector>
#include <string>

namespace BankSim {
    
    class Metrics {
    private:
        std::vector<double> values;
        std::string name;
        std::string unit;
        
    public:
        Metrics(const std::string& metricName, const std::string& metricUnit = "");
        virtual ~Metrics() = default;
        
        // Data management
        void addValue(double value);
        void addValues(const std::vector<double>& values);
        void clear();
        
        // Statistical calculations
        double getSum() const;
        double getAverage() const;
        double getMin() const;
        double getMax() const;
        double getStandardDeviation() const;
        double getMedian() const;
        
        // Getters
        size_t getCount() const { return values.size(); }
        const std::vector<double>& getValues() const { return values; }
        const std::string& getName() const { return name; }
        const std::string& getUnit() const { return unit; }
        
        // String representation
        std::string toString() const;
        std::string toDetailedString() const;
        
        // Operators
        Metrics& operator+=(double value) { addValue(value); return *this; }
    };
    
    // Specialized metrics for banking simulation
    class WaitingTimeMetrics : public Metrics {
    public:
        WaitingTimeMetrics();
        double getAverageWaitingTime() const { return getAverage(); }
    };
    
    class ServiceTimeMetrics : public Metrics {
    public:
        ServiceTimeMetrics();
        double getAverageServiceTime() const { return getAverage(); }
    };
    
    class OccupationMetrics : public Metrics {
    public:
        OccupationMetrics();
        double getOccupationRate() const { return getAverage(); }
    };
}