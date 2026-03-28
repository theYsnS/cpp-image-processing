#pragma once

#include "image.hpp"

namespace imgproc {

Image resize(const Image& src, int new_width, int new_height);
Image rotate(const Image& src, double angle_degrees);
Image flip_horizontal(const Image& src);
Image flip_vertical(const Image& src);
Image crop(const Image& src, int x, int y, int w, int h);

} // namespace imgproc
