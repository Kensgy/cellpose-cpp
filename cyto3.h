#ifndef CYTO3CPP_H_
#define CYTO3CPP_H_

#include <list>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <opencv2/core.hpp>
#include <onnxruntime_cxx_api.h>
#include "fill_voids.hpp"

class Cyto3 {
  std::unique_ptr<Ort::Session> sessionEncoder;
  Ort::Env env{ORT_LOGGING_LEVEL_WARNING, "test"};
  Ort::SessionOptions sessionOptions[1];
  Ort::RunOptions runOptionsEncoder;
  Ort::MemoryInfo memoryInfo{Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault)};
  std::vector<int64_t> inputShapeEncoder;
  std::vector<unsigned short> maskVector;
  std::vector<float> flowErrorsVector;
  bool loadingModel = false;
  bool preprocessing = false;
  bool terminating = false;
  
 public:
  Cyto3();
  ~Cyto3();
  bool clearLoadModelCP();
  void terminatePreprocessingCP();
  bool loadModel(const std::string& encoderPath, int threadsNumber, std::string device);
  void loadingStart();
  void loadingEnd();
  cv::Size getInputSize();
  std::tuple<cv::Mat, cv::Mat> preprocessImage(const cv::Mat& image, const cv::Size &imageSize, const std::vector<int64_t> &channels, int diameter, float cellprob_threshold, int niter, float flow_threshold, int min_size);
  cv::Mat changeFlowThreshold(float flow_threshold, int min_size);
  void preprocessingStart();
  void preprocessingEnd();
};

cv::Mat saveOutputMask(cv::Mat mask, cv::Size imageSize, std::string path);

// 图像融合
/*
 * @brief               Overlay the segmentation on the original image.
 * @param img           The original image.
 * @param segRGBimage   The segmentation RGB image.
 * @param overlay_image The output overlay image.
 * @param alpha         The transparency of the segmentation.
 */
void overlay_image(cv::Mat& img, const cv::Mat& segRGBimage, const std::string& path, cv::Size imageSize, float alpha=0.5f); 

#endif
