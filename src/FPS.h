#include <chrono>
#include <deque>

class FPSMonitor {
    public:
        FPSMonitor() : last_time(std::chrono::steady_clock::now()) {}
    
        double update();
        double getCurrentFPS();
        double getAverageFPS();
        double getInferenceTimeMs();

    private:
        std::deque<double> fps_history;
        const size_t max_history = 30;
        std::chrono::steady_clock::time_point last_time;
        bool first_frame = true;

};