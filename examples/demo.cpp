#include "image.hpp"
#include "filters.hpp"
#include "edge_detector.hpp"
#include "morphology.hpp"
#include "transform.hpp"
#include <iostream>

int main() {
    // Create a test image
    imgproc::Image img(100, 100);
    for (int y = 0; y < 100; y++)
        for (int x = 0; x < 100; x++)
            img(x, y) = imgproc::Pixel(x * 2, y * 2, (x + y));

    auto gray = imgproc::to_grayscale(img);
    auto blurred = imgproc::gaussian_blur(gray, 5, 1.4);
    auto edges = imgproc::sobel(blurred);
    auto resized = imgproc::resize(img, 50, 50);

    std::cout << "Image processing demo complete.\n";
    std::cout << "Original: " << img.width() << "x" << img.height() << "\n";
    std::cout << "Resized:  " << resized.width() << "x" << resized.height() << "\n";

    uint8_t thresh = imgproc::otsu_threshold(gray);
    std::cout << "Otsu threshold: " << (int)thresh << "\n";

    return 0;
}
