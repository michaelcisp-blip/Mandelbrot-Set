#include "ComplexPlane.h"
#include <cmath>
#include <thread>
using namespace std;
ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = { pixelWidth, pixelHeight };
    m_aspectRatio = static_cast<float>(pixelHeight) / pixelWidth;
    m_plane_center = { 0, 0 };
    m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
    m_zoomCount = 0;
    m_state = State::CALCULATING;
    m_mouseLocation = { 0, 0 };
    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(static_cast<size_t>(pixelWidth) * pixelHeight);
}

void ComplexPlane::renderRows(int startRow, int step) //Multithreading
{
    for (int i = startRow; i < m_pixel_size.y; i += step)
    {
        for (int j = 0; j < m_pixel_size.x; j++)
        {
            size_t idx = j + static_cast<size_t>(i) * m_pixel_size.x;
            m_vArray[idx].position = { (float)j, (float)i };
            Vector2f coord = mapPixelToCoords({ j, i });
            size_t iters = countIterations(coord);
            Uint8 r, g, b;
            iterationsToRGB(iters, r, g, b);
            m_vArray[idx].color = { r, g, b };
        }
    }
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
    target.draw(m_vArray);
}

void ComplexPlane::updateRender()
{
    if (m_state == State::CALCULATING)
    {
        const int NUM_THREADS = 8;
        thread threads[NUM_THREADS];

        for (int t = 0; t < NUM_THREADS; t++)
            threads[t] = thread(&ComplexPlane::renderRows, this, t, NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; t++)
            threads[t].join();

        m_state = State::DISPLAYING;
    }
}

void ComplexPlane::zoomIn()
{
    m_zoomCount++;
    float f = pow(BASE_ZOOM, m_zoomCount);
    m_plane_size = { BASE_WIDTH * f, BASE_HEIGHT * m_aspectRatio * f };
    m_state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    m_zoomCount--;
    float f = pow(BASE_ZOOM, m_zoomCount);
    m_plane_size = { BASE_WIDTH * f, BASE_HEIGHT * m_aspectRatio * f };
    m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);
    m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(Text& text)
{
    stringstream ss;
    ss << "Mandelbrot Set\n"
        << "Center: (" << m_plane_center.x << "," << m_plane_center.y << ")\n"
        << "Cursor: (" << m_mouseLocation.x << "," << m_mouseLocation.y << ")\n"
        << "Left-click to Zoom in\n"
        << "Right-click to Zoom out\n";
    text.setString(ss.str());
}

size_t ComplexPlane::countIterations(Vector2f coord)
{
    complex<double> c(coord.x, coord.y);
    complex<double> z = c;
    size_t i = 0;
    while (abs(z) < 2.0 && i < MAX_ITER)
    {
        z = z * z + c;
        i++;
    }
    return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
    if (count >= MAX_ITER)
    {
        r = g = b = 0;
        return;
    }
    float t = sqrt(static_cast<float>(count) / MAX_ITER);
    float h = 270.f * (1.f - t);
    float x = 1.f - fabs(fmod(h / 60.f, 2.f) - 1.f);
    float rf = 0, gf = 0, bf = 0;
    if (h < 60) { rf = 1; gf = x; }
    else if (h < 120) { rf = x; gf = 1; }
    else if (h < 180) { gf = 1; bf = x; }
    else if (h < 240) { gf = x; bf = 1; }
    else { rf = x; bf = 1; }
    r = static_cast<Uint8>(rf * 255);
    g = static_cast<Uint8>(gf * 255);
    b = static_cast<Uint8>(bf * 255);
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
    float x = (static_cast<float>(mousePixel.x) / m_pixel_size.x) * m_plane_size.x
        + (m_plane_center.x - m_plane_size.x / 2.0f);
    float y = (static_cast<float>(mousePixel.y - m_pixel_size.y) / (0 - m_pixel_size.y)) * m_plane_size.y
        + (m_plane_center.y - m_plane_size.y / 2.0f);
    return { x, y };
}