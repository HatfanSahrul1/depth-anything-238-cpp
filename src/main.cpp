#include <iostream>
#include "FPS.h"
#include "DeepAnythingOV.h"

int main()
{
    const std::string video_path = "/home/eros/da_ws/sample/sample.mp4";
    cv::VideoCapture cap(video_path);
    cv::Mat frame;

    cap >> frame;

    DeepAnythingOV deep_anything("/home/eros/da_ws/models/openvino/depth_anything_v2_fp32.xml");

    // Initialize FPS monitor
    FPSMonitor fps_monitor;
    
    // Model type and device info
    std::string model_type = "FP32";  // Adjust based on your model name
    std::string device = "CPU";

    cv::Mat depth_color;
    
    while(true){
        auto loop_start = std::chrono::steady_clock::now();
        
        cap >> frame;
        if (frame.empty()) {
            break;  // Exit if no more frames
        }
        
        // DeepAnything
        depth_color = deep_anything.Run(frame);
        
        // Calculate FPS and inference time
        double avg_fps = fps_monitor.update();
        double inference_time_ms = fps_monitor.getInferenceTimeMs();
        
        // Draw FPS and info on depth_color frame
        cv::putText(depth_color, "Depth Map", cv::Point(10, 30), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 255, 0), 2);
        
        // FPS text (yellow)
        std::string fps_text = cv::format("FPS: %.1f", avg_fps);
        cv::putText(depth_color, fps_text, cv::Point(10, 60), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        // Inference time text (yellow)
        std::string time_text = cv::format("Time: %.1f ms", inference_time_ms);
        cv::putText(depth_color, time_text, cv::Point(10, 85), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        // Model type text (yellow)
        std::string model_text = "Model: " + model_type;
        cv::putText(depth_color, model_text, cv::Point(10, 110), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        // Device text (yellow)
        std::string device_text = "Device: " + device;
        cv::putText(depth_color, device_text, cv::Point(10, 135), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        // Draw FPS on input frame as well
        cv::putText(frame, "Original", cv::Point(10, 30), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0, 255, 0), 2);
        cv::putText(frame, fps_text, cv::Point(10, 60), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        cv::putText(frame, time_text, cv::Point(10, 85), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        cv::imshow("depth", depth_color);
        cv::imshow("input", frame);
        
        // Handle keyboard input
        char key = cv::waitKey(1);
        if (key == 'q' || key == 'Q') {
            break;
        }
    }

    return 0;
}