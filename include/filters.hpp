#pragma once

#include "image.hpp"
#include <vector>

namespace imgproc {

Image gaussian_blur(const Image& src, int kernel_size = 5, double sigma = 1.4);
Image median_filter(const Image& src, int kernel_size = 3);
Image sharpen(const Image& src);
Image box_blur(const Image& src, int kernel_size = 3);

Image convolve(const Image& src, const std::vector<std::vector<float>>& kernel);

// Thresholding
Image threshold_binary(const Image& src, uint8_t thresh);
uint8_t otsu_threshold(const Image& src);

} // namespace imgproc
