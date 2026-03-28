#include "edge_detector.hpp"
#include "filters.hpp"
#include <cmath>
#include <algorithm>

namespace imgproc {

Image sobel_x(const Image& src) {
    return convolve(src, {{-1,0,1},{-2,0,2},{-1,0,1}});
}

Image sobel_y(const Image& src) {
    return convolve(src, {{-1,-2,-1},{0,0,0},{1,2,1}});
}

Image sobel(const Image& src) {
    Image gx = sobel_x(src);
    Image gy = sobel_y(src);
    Image dst(src.width(), src.height());

    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            int mag = static_cast<int>(std::sqrt(
                gx(x,y).r * gx(x,y).r + gy(x,y).r * gy(x,y).r));
            uint8_t v = std::clamp(mag, 0, 255);
            dst(x, y) = Pixel(v, v, v);
        }
    return dst;
}

} // namespace imgproc
