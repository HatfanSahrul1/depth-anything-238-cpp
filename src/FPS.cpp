#include "FPS.h"

double FPSMonitor::update() {
    auto current_time = std::chrono::steady_clock::now();
    
    if (first_frame) {
        first_frame = false;
        last_time = current_time;
        return 0.0;
    }

    // Calculate time difference in milliseconds
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        current_time - last_time).count();
    
    // Calculate FPS (1000 ms / elapsed_ms)
    double fps = (elapsed_ms > 0) ? (1000.0 / elapsed_ms) : 0.0;
    
    // Update history
    fps_history.push_back(fps);
    if (fps_history.size() > max_history) {
        fps_history.pop_front();
    }
    
    last_time = current_time;
    
    // Calculate average FPS
    double sum = 0.0;
    for (double f : fps_history) {
        sum += f;
    }
    return fps_history.empty() ? 0.0 : (sum / fps_history.size());
}

double FPSMonitor::getCurrentFPS() {
    return fps_history.empty() ? 0.0 : fps_history.back();
}

double FPSMonitor::getAverageFPS() {
    double sum = 0.0;
    for (double f : fps_history) {
        sum += f;
    }
    return fps_history.empty() ? 0.0 : (sum / fps_history.size());
}

double FPSMonitor::getInferenceTimeMs() {
    return fps_history.empty() ? 0.0 : (1000.0 / fps_history.back());
}