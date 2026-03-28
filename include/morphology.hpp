#pragma once

#include "image.hpp"

namespace imgproc {

Image erode(const Image& src, int kernel_size = 3);
Image dilate(const Image& src, int kernel_size = 3);
Image morph_open(const Image& src, int kernel_size = 3);
Image morph_close(const Image& src, int kernel_size = 3);

} // namespace imgproc
