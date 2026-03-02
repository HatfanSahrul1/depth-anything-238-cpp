#include <vector>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <openvino/openvino.hpp>


class DeepAnythingOV
{
public:
    DeepAnythingOV(const std::string& model_path);

    cv::Mat Run(const cv::Mat& mat);
    
private:
    void Preprocessing(const cv::Mat& frame);
    void Postprocessing();
    const std::vector<float> mean_ = {0.485f, 0.456f, 0.406f};
    const std::vector<float> std_dev_ = {0.229f, 0.224f, 0.225f};

    ov::CompiledModel compiled_model_;
    ov::InferRequest inference_request_;
    ov::Tensor input_tensor_;
    ov::Tensor output_tensor_;

    float* data_;
    int h_, w_;
    
    cv::Mat float_buffer_;
    cv::Mat rgb_buffer_;
    cv::Mat depth_norm_;
    cv::Mat depth_color_;
    cv::Mat depth_map_;

    cv::Size target_size_;
    cv::Size processed_size_ = cv::Size(640, 480);
    
    std::vector<cv::Mat> channels_;
};