#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <string>

#include "ComplexPlane.h"

using namespace sf;
using namespace std;

namespace {

void printUsage(std::ostream& output) {
    output << "Usage: mandelbrot [--help | --snapshot FILE.png]\n";
}

int saveSnapshot(const std::string& path) {
    constexpr unsigned width = 320;
    constexpr unsigned height = 200;
    sf::RenderTexture target;
    if (!target.create(width, height)) {
        std::cerr << "Could not create a graphics target for the snapshot.\n";
        return EXIT_FAILURE;
    }
    ComplexPlane plane(width, height);
    plane.updateRender();
    target.clear(sf::Color::Black);
    target.draw(plane);
    target.display();
    if (!target.getTexture().copyToImage().saveToFile(path)) {
        std::cerr << "Could not save the snapshot to " << path << ".\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        printUsage(std::cout);
        return EXIT_SUCCESS;
    }
    if (argc == 3 && std::string(argv[1]) == "--snapshot") {
        return saveSnapshot(argv[2]);
    }
    if (argc != 1) {
        printUsage(std::cerr);
        return EXIT_FAILURE;
    }
    std::cout << "Program started" << std::endl;

    int desktopWidth  = VideoMode::getDesktopMode().width;
    int desktopHeight = VideoMode::getDesktopMode().height;

    RenderWindow window(VideoMode(desktopWidth, desktopHeight),"Mandelbrot");

    window.setFramerateLimit(60);

    ComplexPlane plane(desktopWidth, desktopHeight);

    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Error loading font\n";
    }

    Text uiText;
    uiText.setFont(font);
    uiText.setCharacterSize(18);
    uiText.setFillColor(Color::White);

    // ============================
    // Main Loop
    // ============================
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                break;
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape) {
                    window.close();
                    break;
                }
                if (event.key.code == Keyboard::R) {
                    plane.resetView();
                    const auto cursor = Mouse::getPosition(window);
                    plane.setMouseLocation(cursor);
                }
            }

            if (event.type == Event::Resized && event.size.width > 0 && event.size.height > 0)
            {
                plane.resize(static_cast<int>(event.size.width), static_cast<int>(event.size.height));
                window.setView(View(FloatRect(0.f, 0.f, static_cast<float>(event.size.width),
                                              static_cast<float>(event.size.height))));
            }

            if (event.type == Event::MouseButtonPressed)
            {
                Vector2i pixel(event.mouseButton.x, event.mouseButton.y);

                if (event.mouseButton.button == Mouse::Left) {
                    plane.setCenter(pixel);
                    plane.zoomIn();
                }

                if (event.mouseButton.button == Mouse::Right) {
                    plane.setCenter(pixel);
                    plane.zoomOut();
                }
            }
            if (event.type == Event::MouseMoved)
            {
                plane.setMouseLocation(
                    Vector2i(event.mouseMove.x, event.mouseMove.y)
                );
            }
        }

        if (!window.isOpen()) {
            break;
        }

        // ============================
        // Update Scene
        // ============================
        plane.updateRender();
        plane.loadText(uiText);

        // ============================
        // Draw Scene
        // ============================
        window.clear(Color::Black);

        window.draw(plane);
        window.draw(uiText);

        window.display();
    }

    return 0;
}
