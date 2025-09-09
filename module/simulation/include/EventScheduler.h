#pragma once

#include "DataStructures.h"
#include <vector>
#include <queue>
#include <functional>

namespace BankSim {
    
    class EventScheduler {
    private:
        // Priority queue for events (sorted by timestamp)
        std::priority_queue<SimulationEvent, std::vector<SimulationEvent>, 
                           std::function<bool(const SimulationEvent&, const SimulationEvent&)>> eventQueue;
        
        std::vector<SimulationEvent> processedEvents;
        
    public:
        EventScheduler();
        virtual ~EventScheduler() = default;
        
        // Event management
        void scheduleEvent(const SimulationEvent& event);
        void scheduleEvent(int timestamp, const std::string& eventType, const std::string& data);
        
        // Event processing
        std::vector<SimulationEvent> getEventsAt(int currentTime);
        std::vector<SimulationEvent> getAllScheduledEvents() const;
        
        // Event queries
        bool hasEventsAt(int timestamp) const;
        int getNextEventTime() const;
        size_t getEventCount() const { return eventQueue.size(); }
        
        // Cleanup
        void clear();
        void clearProcessedEvents() { processedEvents.clear(); }
        
        // History
        const std::vector<SimulationEvent>& getProcessedEvents() const { return processedEvents; }
    };
}