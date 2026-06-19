/*******************************************************************************
 * canvas_nodes.hpp — ImageDisplay (cv::Mat → cv::imshow)
 ******************************************************************************/

#pragma once

#include <atomic>
#include <fins/node.hpp>
#include <opencv2/opencv.hpp>

class ImageDisplay : public fins::Node {
public:
  void define() override {
    set_name("ImageDisplay");
    set_description("cv::Mat 图像可视化窗口");
    set_category("Visual");
    register_input<cv::Mat>("image", &ImageDisplay::on_image);
  }
  void initialize() override {
    win_ = "Canvas_" + std::to_string(++counter_);
  }
  void run() override {}
  void pause() override { cv::destroyAllWindows(); }
  void reset() override { cv::destroyAllWindows(); }

  void on_image(const cv::Mat &frame, fins::AcqTime) {
    if (frame.empty()) return;
    cv::imshow(win_, frame);
    cv::waitKey(1);
  }

private:
  std::string win_ = "Canvas";
  static std::atomic<int> counter_;
};
std::atomic<int> ImageDisplay::counter_{0};
EXPORT_NODE(ImageDisplay)
