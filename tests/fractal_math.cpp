#include "../FractalMath.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

void check(bool condition, const char* description) {
    if (!condition) {
        std::cerr << description << '\n';
        std::exit(EXIT_FAILURE);
    }
}

bool near(float left, float right) {
    return std::abs(left - right) < 1e-6f;
}

int main() {
    for (const int width : {600, 1200}) {
        constexpr int height = 800;
        const fractal::Point center{0.5f, -0.25f};
        const auto extent = fractal::planeSize(4.0f, width, height);
        const auto middle = fractal::pixelToComplex(
            width / 2, height / 2, width, height, center, extent);
        const auto right = fractal::pixelToComplex(
            width / 2 + 1, height / 2, width, height, center, extent);
        const auto above = fractal::pixelToComplex(
            width / 2, height / 2 - 1, width, height, center, extent);
        check(near(middle.x, center.x) && near(middle.y, center.y),
              "middle pixel should map to the selected complex center");
        check(right.x > middle.x && above.y > middle.y &&
                  near(right.x - middle.x, above.y - middle.y),
              "world units per pixel must be equal on both axes");
        const auto zoom = fractal::planeSize(2.0f, width, height);
        check(near(zoom.x, extent.x / 2) && near(zoom.y, extent.y / 2),
              "zoom must scale both axes equally");
    }
    check(fractal::escapeIterations({0.0f, 0.0f}, 64) == 64,
          "origin should not escape");
    check(fractal::escapeIterations({3.0f, 0.0f}, 64) == 1,
          "3 should escape on the first iteration");
    check(fractal::escapeIterations({1.0f, 0.0f}, 64) == 3,
          "1 should escape on the third iteration");
    check(fractal::escapeIterations({3.0f, 0.0f}, 0) == 0,
          "zero iteration budget should never iterate");
}
