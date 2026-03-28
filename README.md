# Image Processing Library

[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org)
[![CMake](https://img.shields.io/badge/CMake-3.20+-green.svg)](https://cmake.org)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Lightweight image processing library written in modern C++17. Implements fundamental computer vision algorithms from scratch without external dependencies. Designed for educational purposes and embedded systems where OpenCV is too heavy.

## Features

- **Image I/O**: Load/save BMP and PPM formats
- **Color Operations**: RGB/Grayscale conversion, histogram equalization, brightness/contrast
- **Filters**: Gaussian blur, median filter, Sobel edge detection, sharpening
- **Morphology**: Erosion, dilation, opening, closing
- **Feature Detection**: Harris corner detection, simple blob detection
- **Transformations**: Resize, rotate, flip, crop
- **Thresholding**: Binary, Otsu's method, adaptive

## Build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## Usage

```cpp
#include "image.hpp"
#include "filters.hpp"
#include "edge_detector.hpp"

int main() {
    imgproc::Image img("input.bmp");

    // Convert to grayscale
    auto gray = imgproc::to_grayscale(img);

    // Apply Gaussian blur
    auto blurred = imgproc::gaussian_blur(gray, 5, 1.4);

    // Detect edges
    auto edges = imgproc::sobel(blurred);

    edges.save("edges.bmp");
    return 0;
}
```

## License

MIT License - see [LICENSE](LICENSE) for details.
