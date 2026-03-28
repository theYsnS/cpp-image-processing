#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace imgproc {

struct Pixel {
    uint8_t r, g, b;
    Pixel() : r(0), g(0), b(0) {}
    Pixel(uint8_t r, uint8_t g, uint8_t b) : r(r), g(g), b(b) {}
    uint8_t grayscale() const { return static_cast<uint8_t>(0.299 * r + 0.587 * g + 0.114 * b); }
};

class Image {
public:
    Image() = default;
    Image(int width, int height);
    explicit Image(const std::string& path);

    bool load(const std::string& path);
    bool save(const std::string& path) const;

    int width() const { return width_; }
    int height() const { return height_; }

    Pixel& at(int x, int y);
    const Pixel& at(int x, int y) const;

    Pixel& operator()(int x, int y) { return at(x, y); }
    const Pixel& operator()(int x, int y) const { return at(x, y); }

    Image clone() const;

private:
    int width_{0}, height_{0};
    std::vector<Pixel> data_;

    bool load_bmp(const std::string& path);
    bool save_bmp(const std::string& path) const;
};

Image to_grayscale(const Image& src);
Image adjust_brightness(const Image& src, int value);
Image adjust_contrast(const Image& src, float factor);

} // namespace imgproc
