#include "ComplexPlane.h"
#include "FractalMath.h"

#include <SFML/Graphics/RenderTarget.hpp>
#include <cmath>
#include <sstream>


ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
    : m_state(State::Calculating), m_plane_center{0, 0}, m_zoomCount(0) {
    m_vArray.setPrimitiveType(Points);
    resize(pixelWidth, pixelHeight);
}

void ComplexPlane::resize(int pixelWidth, int pixelHeight) {
    if (pixelWidth <= 0 || pixelHeight <= 0) {
        return;
    }
    m_pixel_size = {pixelWidth, pixelHeight};
    m_vArray.resize(static_cast<std::size_t>(pixelWidth) * pixelHeight);
    updatePlaneSize();
    m_state = State::Calculating;
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const {

    target.draw(m_vArray, states);

}
void ComplexPlane::updateRender() {

    if (m_state == State::Calculating) {
        for (int i = 0; i < m_pixel_size.y; i++) {
            for (int j = 0; j < m_pixel_size.x; j++) {
                auto& vertex = m_vArray[static_cast<std::size_t>(i) * m_pixel_size.x + j];
                vertex.position = { (float)j,(float)i };
                Vector2f curr_pixel = mapPixelToCoords(Vector2i(j, i));
                std::size_t num_iterations = fractal::escapeIterations({curr_pixel.x, curr_pixel.y}, MAX_ITER);
                Uint8 r, g, b;
                iterationsToRGB(num_iterations, r, g, b);
                vertex.color = Color(r, g, b);
            }
        }
        m_state = State::Displaying;
    }

}
void ComplexPlane::zoomIn() {

    m_zoomCount++;
    updatePlaneSize();
    m_state = State::Calculating;

}
void ComplexPlane::zoomOut() {

    m_zoomCount -= 1;
    updatePlaneSize();
    m_state = State::Calculating;

}
void ComplexPlane::resetView() {
    m_plane_center = {0, 0};
    m_zoomCount = 0;
    updatePlaneSize();
    m_state = State::Calculating;
}

void ComplexPlane::setCenter(Vector2i mousePixel) {
    m_plane_center = mapPixelToCoords(mousePixel);
    m_state = State::Calculating;
}
void ComplexPlane::setMouseLocation(Vector2i mousePixel) {
     m_mouseLocation = mapPixelToCoords(mousePixel);
}
void ComplexPlane::loadText(Text& text) {
    std::ostringstream ss;
    ss << "Mandelbrot Set" << '\n';
    ss << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << '\n';
    ss << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << '\n';
    ss << "Left-click to Zoom in" << '\n';
    ss << "Right-click to Zoom out" << '\n';
    ss << "R to reset the view" << '\n';
    text.setString(ss.str());
}
void ComplexPlane::updatePlaneSize() {
    const auto width = static_cast<float>(BASE_WIDTH * std::pow(BASE_ZOOM, m_zoomCount));
    const auto extent = fractal::planeSize(width, m_pixel_size.x, m_pixel_size.y);
    m_plane_size = {extent.x, extent.y};
}
void ComplexPlane::iterationsToRGB(std::size_t count, Uint8& r, Uint8& g, Uint8& b) {
    if (count >= MAX_ITER) 
    { 
        r = g = b = 0; 
        return; 
    }

    float n = (float)count / MAX_ITER;

    if (n < 0.2) {
        r = 128;
        g = 0;
        b = 128;
    }
    else if (n < 0.4) {
        r = 64;
        g = 224;
        b = 208;
    }
    else if (n < 0.6) {
        r = 0;
        g = 225;
        b = 0;
    }
    else if (n < 0.8f) {
        r = 255;
        g = 255;
        b = 0;
    }
    else {
        r = 255;
        g = 0;
        b = 0;
    }
}
Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel) {
    const auto point = fractal::pixelToComplex(mousePixel.x, mousePixel.y,
                                               m_pixel_size.x, m_pixel_size.y,
                                               {m_plane_center.x, m_plane_center.y},
                                               {m_plane_size.x, m_plane_size.y});
    return {point.x, point.y};
}
