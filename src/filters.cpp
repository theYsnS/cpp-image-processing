#include "filters.hpp"
#include <cmath>
#include <algorithm>
#include <numeric>

namespace imgproc {

Image convolve(const Image& src, const std::vector<std::vector<float>>& kernel) {
    int kh = kernel.size(), kw = kernel[0].size();
    int pad_y = kh / 2, pad_x = kw / 2;
    Image dst(src.width(), src.height());

    for (int y = 0; y < src.height(); y++) {
        for (int x = 0; x < src.width(); x++) {
            float sum_r = 0, sum_g = 0, sum_b = 0;
            for (int ky = 0; ky < kh; ky++) {
                for (int kx = 0; kx < kw; kx++) {
                    int sy = std::clamp(y + ky - pad_y, 0, src.height() - 1);
                    int sx = std::clamp(x + kx - pad_x, 0, src.width() - 1);
                    float w = kernel[ky][kx];
                    sum_r += src(sx, sy).r * w;
                    sum_g += src(sx, sy).g * w;
                    sum_b += src(sx, sy).b * w;
                }
            }
            dst(x, y) = Pixel(
                std::clamp((int)sum_r, 0, 255),
                std::clamp((int)sum_g, 0, 255),
                std::clamp((int)sum_b, 0, 255)
            );
        }
    }
    return dst;
}

Image gaussian_blur(const Image& src, int size, double sigma) {
    std::vector<std::vector<float>> kernel(size, std::vector<float>(size));
    float sum = 0;
    int half = size / 2;
    for (int y = -half; y <= half; y++)
        for (int x = -half; x <= half; x++) {
            float val = std::exp(-(x*x + y*y) / (2 * sigma * sigma));
            kernel[y+half][x+half] = val;
            sum += val;
        }
    for (auto& row : kernel) for (auto& v : row) v /= sum;
    return convolve(src, kernel);
}

Image sharpen(const Image& src) {
    return convolve(src, {{0,-1,0},{-1,5,-1},{0,-1,0}});
}

Image box_blur(const Image& src, int size) {
    float val = 1.0f / (size * size);
    std::vector<std::vector<float>> kernel(size, std::vector<float>(size, val));
    return convolve(src, kernel);
}

Image threshold_binary(const Image& src, uint8_t thresh) {
    Image dst(src.width(), src.height());
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            uint8_t v = src(x, y).grayscale() > thresh ? 255 : 0;
            dst(x, y) = Pixel(v, v, v);
        }
    return dst;
}

uint8_t otsu_threshold(const Image& src) {
    int hist[256] = {};
    int total = src.width() * src.height();
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++)
            hist[src(x, y).grayscale()]++;

    double sum = 0;
    for (int i = 0; i < 256; i++) sum += i * hist[i];

    double sum_b = 0;
    int w_b = 0;
    double max_var = 0;
    uint8_t threshold = 0;

    for (int t = 0; t < 256; t++) {
        w_b += hist[t];
        if (w_b == 0) continue;
        int w_f = total - w_b;
        if (w_f == 0) break;
        sum_b += t * hist[t];
        double mean_b = sum_b / w_b;
        double mean_f = (sum - sum_b) / w_f;
        double var = (double)w_b * w_f * (mean_b - mean_f) * (mean_b - mean_f);
        if (var > max_var) { max_var = var; threshold = t; }
    }
    return threshold;
}

} // namespace imgproc
