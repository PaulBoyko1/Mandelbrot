#include "../ComplexPlane.h"

#include <SFML/Graphics/RenderTexture.hpp>
#include <cstdlib>
#include <iostream>

namespace {

sf::Image render(sf::RenderTexture& target, ComplexPlane& plane) {
    plane.updateRender();
    target.clear(sf::Color::Red);
    target.draw(plane);
    target.display();
    return target.getTexture().copyToImage();
}

} // namespace

int main() {
    constexpr int width = 96;
    constexpr int height = 60;
    sf::RenderTexture target;
    if (!target.create(width, height)) {
        std::cerr << "Unable to create the SFML render texture.\n";
        return EXIT_FAILURE;
    }

    ComplexPlane plane(width, height);
    const sf::Color outside{128, 0, 128};
    const auto first = render(target, plane);
    if (first.getPixel(width / 2, height / 2) != sf::Color::Black ||
        first.getPixel(0, 0) != outside) {
        std::cerr << "Expected an in-set center and an escaped corner.\n";
        return EXIT_FAILURE;
    }

    plane.setCenter({0, 0});
    plane.zoomIn();
    const auto zoomed = render(target, plane);
    if (zoomed.getPixel(width / 2, height / 2) != outside) {
        std::cerr << "The zoomed frame did not update after recentering.\n";
        return EXIT_FAILURE;
    }
}
