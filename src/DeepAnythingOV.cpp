#include "DeepAnythingOV.h"

DeepAnythingOV::DeepAnythingOV(const std::string& model_path)
{
    ov::Core core;
    std::shared_ptr<ov::Model> model = core.read_model(model_path);
    
    compiled_model_ = core.compile_model(model, "CPU");
    inference_request_ = compiled_model_.create_infer_request();
    
    auto input_shape = model->input().get_shape();
    target_size_ = cv::Size(input_shape[3], input_shape[2]);

    h_ = target_size_.height;
    w_ = target_size_.width;

    input_tensor_ = ov::Tensor(ov::element::f32, {1, 3, h_, w_});
    data_ = input_tensor_.data<float>();

    rgb_buffer_.create(target_size_, CV_8UC3);
    float_buffer_.create(target_size_, CV_32FC3);
    depth_norm_.create(target_size_, CV_8UC1);
    depth_color_.create(target_size_, CV_8UC3);

    channels_ = std::vector<cv::Mat>(3);
}

void DeepAnythingOV::Preprocessing(const cv::Mat& frame)
{
    cv::resize(frame, rgb_buffer_, target_size_, 0, 0, cv::INTER_LINEAR);
    cv::cvtColor(rgb_buffer_, float_buffer_, cv::COLOR_BGR2RGB);
    float_buffer_.convertTo(float_buffer_, CV_32F, 1.0/255.0);

    cv::split(float_buffer_, channels_);

    for (int c = 0; c < 3; ++c) {
        float* dst = data_ + c * h_ * w_;
        float* src = (float*)channels_[c].data;
        const float mean = mean_[c];
        const float std = std_dev_[c];
        
        for (int i = 0; i < h_ * w_; ++i) {
            dst[i] = (src[i] - mean) / std;
        }
    }
}

cv::Mat DeepAnythingOV::Run(const cv::Mat& mat)
{
    if (mat.empty()) return cv::Mat(); 

    Preprocessing(mat);
    inference_request_.set_input_tensor(input_tensor_);
    inference_request_.infer();
    Postprocessing();

    return depth_color_;
}

void DeepAnythingOV::Postprocessing()
{
    output_tensor_ = inference_request_.get_output_tensor();
    const float* depth_data = output_tensor_.data<const float>();
    depth_map_ = cv::Mat(target_size_.height, target_size_.width, CV_32F, const_cast<float*>(depth_data));

    cv::normalize(depth_map_, depth_norm_, 0, 255, cv::NORM_MINMAX);
    depth_norm_.convertTo(depth_norm_, CV_8U);
    
    cv::applyColorMap(depth_norm_, depth_color_, cv::COLORMAP_MAGMA);
    
    cv::resize(depth_color_, depth_color_, processed_size_, 0, 0, cv::INTER_LINEAR);
}