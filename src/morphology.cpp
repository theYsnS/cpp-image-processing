#include "morphology.hpp"
#include <algorithm>

namespace imgproc {

Image erode(const Image& src, int size) {
    Image dst(src.width(), src.height());
    int half = size / 2;
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            uint8_t min_v = 255;
            for (int ky = -half; ky <= half; ky++)
                for (int kx = -half; kx <= half; kx++) {
                    int sy = std::clamp(y+ky, 0, src.height()-1);
                    int sx = std::clamp(x+kx, 0, src.width()-1);
                    min_v = std::min(min_v, src(sx, sy).grayscale());
                }
            dst(x, y) = Pixel(min_v, min_v, min_v);
        }
    return dst;
}

Image dilate(const Image& src, int size) {
    Image dst(src.width(), src.height());
    int half = size / 2;
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            uint8_t max_v = 0;
            for (int ky = -half; ky <= half; ky++)
                for (int kx = -half; kx <= half; kx++) {
                    int sy = std::clamp(y+ky, 0, src.height()-1);
                    int sx = std::clamp(x+kx, 0, src.width()-1);
                    max_v = std::max(max_v, src(sx, sy).grayscale());
                }
            dst(x, y) = Pixel(max_v, max_v, max_v);
        }
    return dst;
}

Image morph_open(const Image& src, int size) { return dilate(erode(src, size), size); }
Image morph_close(const Image& src, int size) { return erode(dilate(src, size), size); }

} // namespace imgproc
