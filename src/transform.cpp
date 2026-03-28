#include "transform.hpp"
#include <cmath>
#include <algorithm>

namespace imgproc {

Image resize(const Image& src, int nw, int nh) {
    Image dst(nw, nh);
    float sx = (float)src.width() / nw, sy = (float)src.height() / nh;
    for (int y = 0; y < nh; y++)
        for (int x = 0; x < nw; x++) {
            int ox = std::min((int)(x * sx), src.width() - 1);
            int oy = std::min((int)(y * sy), src.height() - 1);
            dst(x, y) = src(ox, oy);
        }
    return dst;
}

Image flip_horizontal(const Image& src) {
    Image dst(src.width(), src.height());
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++)
            dst(src.width() - 1 - x, y) = src(x, y);
    return dst;
}

Image flip_vertical(const Image& src) {
    Image dst(src.width(), src.height());
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++)
            dst(x, src.height() - 1 - y) = src(x, y);
    return dst;
}

Image crop(const Image& src, int cx, int cy, int cw, int ch) {
    Image dst(cw, ch);
    for (int y = 0; y < ch; y++)
        for (int x = 0; x < cw; x++)
            dst(x, y) = src(std::clamp(cx+x, 0, src.width()-1), std::clamp(cy+y, 0, src.height()-1));
    return dst;
}

} // namespace imgproc
