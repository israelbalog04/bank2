#include "TimeManager.h"
#include <algorithm>

namespace BankSim {
    
    TimeManager::TimeManager(int maxSimulationTime) 
        : currentTime(0), maxTime(maxSimulationTime), paused(false) {
    }
    
    void TimeManager::tick() {
        if (!paused && currentTime < maxTime) {
            currentTime++;
        }
    }
    
    double TimeManager::getProgress() const {
        if (maxTime <= 0) {
            return 0.0;
        }
        return std::min(1.0, static_cast<double>(currentTime) / static_cast<double>(maxTime));
    }
    
    int TimeManager::getRemainingTime() const {
        return std::max(0, maxTime - currentTime);
    }
}