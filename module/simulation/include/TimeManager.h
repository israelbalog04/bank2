#pragma once

namespace BankSim {
    
    class TimeManager {
    private:
        int currentTime;
        int maxTime;
        bool paused;
        
    public:
        TimeManager(int maxSimulationTime = 1000);
        virtual ~TimeManager() = default;
        
        // Time control
        void tick(); // Advance time by 1 unit
        void pause() { paused = true; }
        void resume() { paused = false; }
        void reset() { currentTime = 0; paused = false; }
        
        // Time queries
        int getCurrentTime() const { return currentTime; }
        int getMaxTime() const { return maxTime; }
        bool isPaused() const { return paused; }
        bool isComplete() const { return currentTime >= maxTime; }
        
        // Time calculations
        double getProgress() const; // 0.0 to 1.0
        int getRemainingTime() const;
        
        // Configuration
        void setMaxTime(int time) { maxTime = time; }
    };
}