#include "EventScheduler.h"
#include <algorithm>

namespace BankSim {
    
    EventScheduler::EventScheduler() 
        : eventQueue([](const SimulationEvent& a, const SimulationEvent& b) {
            return a.timestamp > b.timestamp; // Min-heap (earliest events first)
          }) {
    }
    
    void EventScheduler::scheduleEvent(const SimulationEvent& event) {
        eventQueue.push(event);
    }
    
    void EventScheduler::scheduleEvent(int timestamp, const std::string& eventType, const std::string& data) {
        SimulationEvent event;
        event.timestamp = timestamp;
        event.eventType = eventType;
        event.data = data;
        scheduleEvent(event);
    }
    
    std::vector<SimulationEvent> EventScheduler::getEventsAt(int currentTime) {
        std::vector<SimulationEvent> currentEvents;
        
        while (!eventQueue.empty() && eventQueue.top().timestamp <= currentTime) {
            SimulationEvent event = eventQueue.top();
            eventQueue.pop();
            
            if (event.timestamp == currentTime) {
                currentEvents.push_back(event);
            }
            processedEvents.push_back(event);
        }
        
        return currentEvents;
    }
    
    std::vector<SimulationEvent> EventScheduler::getAllScheduledEvents() const {
        std::vector<SimulationEvent> events;
        
        // Create a copy of the queue to iterate without modifying original
        auto tempQueue = eventQueue;
        while (!tempQueue.empty()) {
            events.push_back(tempQueue.top());
            tempQueue.pop();
        }
        
        // Sort by timestamp
        std::sort(events.begin(), events.end(), 
                 [](const SimulationEvent& a, const SimulationEvent& b) {
                     return a.timestamp < b.timestamp;
                 });
        
        return events;
    }
    
    bool EventScheduler::hasEventsAt(int timestamp) const {
        auto tempQueue = eventQueue;
        while (!tempQueue.empty()) {
            if (tempQueue.top().timestamp == timestamp) {
                return true;
            }
            tempQueue.pop();
        }
        return false;
    }
    
    int EventScheduler::getNextEventTime() const {
        if (eventQueue.empty()) {
            return -1; // No events scheduled
        }
        return eventQueue.top().timestamp;
    }
    
    void EventScheduler::clear() {
        while (!eventQueue.empty()) {
            eventQueue.pop();
        }
        processedEvents.clear();
    }
}