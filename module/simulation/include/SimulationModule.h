#pragma once

#include "ModuleInterface.h"
#include "EventScheduler.h"
#include "TimeManager.h"
#include <memory>

namespace BankSim {
    
    class SimulationModule : public ISimulationModule {
    private:
        SimulationConfig config;
        std::unique_ptr<TimeManager> timeManager;
        std::unique_ptr<EventScheduler> eventScheduler;
        
    public:
        SimulationModule();
        virtual ~SimulationModule() = default;
        
        // IModule interface
        bool processEvent(const SimulationEvent& event) override;
        std::string getStateJson() const override;
        void update(int currentTime) override;
        bool initialize(const SimulationConfig& config) override;
        void reset() override;
        std::string getModuleName() const override { return "SimulationModule"; }
        
        // ISimulationModule interface
        bool shouldGenerateClient(int currentTime, int interval) const override;
        void scheduleEvent(const SimulationEvent& event) override;
        std::vector<SimulationEvent> getScheduledEvents(int currentTime) const override;
        bool isSimulationComplete() const override;
    };
}