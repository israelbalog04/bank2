#include "SimulationModule.h"

namespace BankSim {
    
    SimulationModule::SimulationModule() {
    }
    
    bool SimulationModule::initialize(const SimulationConfig& config) {
        this->config = config;
        
        timeManager = std::make_unique<TimeManager>(config.simulationDuration);
        eventScheduler = std::make_unique<EventScheduler>();
        
        return true;
    }
    
    void SimulationModule::reset() {
        if (timeManager) {
            timeManager->reset();
        }
        if (eventScheduler) {
            eventScheduler->clear();
        }
    }
    
    bool SimulationModule::processEvent(const SimulationEvent& event) {
        if (eventScheduler) {
            eventScheduler->scheduleEvent(event);
            return true;
        }
        return false;
    }
    
    std::string SimulationModule::getStateJson() const {
        // TODO: Implement JSON state representation
        return "{\"module\":\"simulation\",\"time\":" + 
               std::to_string(timeManager ? timeManager->getCurrentTime() : 0) + "}";
    }
    
    void SimulationModule::update(int currentTime) {
        // TODO: Update time manager and process scheduled events
        if (timeManager && !timeManager->isPaused()) {
            // Time is managed externally, just track it
        }
    }
    
    bool SimulationModule::shouldGenerateClient(int currentTime, int interval) const {
        return (currentTime % interval) == 0 && currentTime > 0;
    }
    
    void SimulationModule::scheduleEvent(const SimulationEvent& event) {
        if (eventScheduler) {
            eventScheduler->scheduleEvent(event);
        }
    }
    
    std::vector<SimulationEvent> SimulationModule::getScheduledEvents(int currentTime) const {
        if (eventScheduler) {
            return eventScheduler->getEventsAt(currentTime);
        }
        return {};
    }
    
    bool SimulationModule::isSimulationComplete() const {
        return timeManager ? timeManager->isComplete() : false;
    }
}