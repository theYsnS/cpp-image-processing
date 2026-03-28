#include "image.hpp"
#include <fstream>
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace imgproc {

Image::Image(int width, int height)
    : width_(width), height_(height), data_(width * height) {}

Image::Image(const std::string& path) {
    if (!load(path))
        throw std::runtime_error("Failed to load image: " + path);
}

bool Image::load(const std::string& path) {
    if (path.size() >= 4 && path.substr(path.size() - 4) == ".bmp")
        return load_bmp(path);
    return false;
}

bool Image::save(const std::string& path) const {
    if (path.size() >= 4 && path.substr(path.size() - 4) == ".bmp")
        return save_bmp(path);
    return false;
}

Pixel& Image::at(int x, int y) {
    return data_[y * width_ + x];
}

const Pixel& Image::at(int x, int y) const {
    return data_[y * width_ + x];
}

Image Image::clone() const {
    Image copy(width_, height_);
    copy.data_ = data_;
    return copy;
}

bool Image::load_bmp(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return false;

    uint8_t header[54];
    file.read(reinterpret_cast<char*>(header), 54);

    width_ = *reinterpret_cast<int32_t*>(&header[18]);
    height_ = *reinterpret_cast<int32_t*>(&header[22]);
    int bpp = *reinterpret_cast<int16_t*>(&header[28]);

    if (bpp != 24) return false;

    data_.resize(width_ * height_);
    int row_size = ((width_ * 3 + 3) / 4) * 4;
    std::vector<uint8_t> row_data(row_size);

    for (int y = height_ - 1; y >= 0; y--) {
        file.read(reinterpret_cast<char*>(row_data.data()), row_size);
        for (int x = 0; x < width_; x++) {
            data_[y * width_ + x] = Pixel(row_data[x*3+2], row_data[x*3+1], row_data[x*3]);
        }
    }
    return true;
}

bool Image::save_bmp(const std::string& path) const {
    std::ofstream file(path, std::ios::binary);
    if (!file) return false;

    int row_size = ((width_ * 3 + 3) / 4) * 4;
    int data_size = row_size * height_;
    int file_size = 54 + data_size;

    uint8_t header[54] = {};
    header[0] = 'B'; header[1] = 'M';
    *reinterpret_cast<int32_t*>(&header[2]) = file_size;
    *reinterpret_cast<int32_t*>(&header[10]) = 54;
    *reinterpret_cast<int32_t*>(&header[14]) = 40;
    *reinterpret_cast<int32_t*>(&header[18]) = width_;
    *reinterpret_cast<int32_t*>(&header[22]) = height_;
    *reinterpret_cast<int16_t*>(&header[26]) = 1;
    *reinterpret_cast<int16_t*>(&header[28]) = 24;

    file.write(reinterpret_cast<char*>(header), 54);

    std::vector<uint8_t> row_data(row_size, 0);
    for (int y = height_ - 1; y >= 0; y--) {
        for (int x = 0; x < width_; x++) {
            const auto& p = data_[y * width_ + x];
            row_data[x*3] = p.b; row_data[x*3+1] = p.g; row_data[x*3+2] = p.r;
        }
        file.write(reinterpret_cast<char*>(row_data.data()), row_size);
    }
    return true;
}

Image to_grayscale(const Image& src) {
    Image dst(src.width(), src.height());
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            uint8_t g = src(x, y).grayscale();
            dst(x, y) = Pixel(g, g, g);
        }
    return dst;
}

Image adjust_brightness(const Image& src, int value) {
    Image dst = src.clone();
    for (int y = 0; y < src.height(); y++)
        for (int x = 0; x < src.width(); x++) {
            auto& p = dst(x, y);
            p.r = std::clamp(p.r + value, 0, 255);
            p.g = std::clamp(p.g + value, 0, 255);
            p.b = std::clamp(p.b + value, 0, 255);
        }
    return dst;
}

} // namespace imgproc
