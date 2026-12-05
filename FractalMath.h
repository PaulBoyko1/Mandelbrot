#pragma once

#include <complex>
#include <cstddef>

namespace fractal {

struct Point {
    float x;
    float y;
};

inline Point planeSize(float worldWidth, int pixelWidth, int pixelHeight) {
    return {worldWidth, worldWidth * pixelHeight / pixelWidth};
}

inline Point pixelToComplex(int x, int y, int width, int height,
                           Point center, Point extent) {
    return {center.x + (static_cast<float>(x) / width - 0.5f) * extent.x,
            center.y + (0.5f - static_cast<float>(y) / height) * extent.y};
}

inline std::size_t escapeIterations(Point coord, std::size_t maxIterations) {
    const std::complex<float> c{coord.x, coord.y};
    std::complex<float> z{};
    std::size_t count = 0;

    while (std::abs(z) <= 2.0f && count < maxIterations) {
        z = z * z + c;
        ++count;
    }
    return count;
}

} // namespace fractal
