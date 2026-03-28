#pragma once

#include "image.hpp"

namespace imgproc {

Image sobel(const Image& src);
Image sobel_x(const Image& src);
Image sobel_y(const Image& src);
Image canny(const Image& src, double low_thresh = 50, double high_thresh = 150);

} // namespace imgproc
