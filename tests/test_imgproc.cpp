#include "image.hpp"
#include "filters.hpp"
#include "edge_detector.hpp"
#include "transform.hpp"
#include <cassert>
#include <iostream>

int main() {
    imgproc::Image img(50, 50);
    assert(img.width() == 50);
    assert(img.height() == 50);

    img(10, 10) = imgproc::Pixel(255, 0, 0);
    assert(img(10, 10).r == 255);

    auto gray = imgproc::to_grayscale(img);
    assert(gray(10, 10).r == gray(10, 10).g);

    auto resized = imgproc::resize(img, 25, 25);
    assert(resized.width() == 25);

    auto flipped = imgproc::flip_horizontal(img);
    assert(flipped.width() == 50);

    auto blurred = imgproc::gaussian_blur(gray, 3, 1.0);
    assert(blurred.width() == 50);

    auto edges = imgproc::sobel(gray);
    assert(edges.width() == 50);

    std::cout << "All tests passed!\n";
    return 0;
}
