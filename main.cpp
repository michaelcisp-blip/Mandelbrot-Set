#include <SFML/Graphics.hpp>
#include <iostream>
#include "ComplexPlane.h"

using namespace sf;
using namespace std;

int main()
{
    int width = VideoMode::getDesktopMode().width / 2;
    int height = VideoMode::getDesktopMode().height / 2;

    RenderWindow window(VideoMode(width, height), "Mandelbrot Set", Style::Default);
    ComplexPlane plane(width, height);

    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "Error" << endl;
        return 1;
    }
    Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(Color::White);
    text.setPosition(10, 10);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed)
            {
                Vector2i pos(event.mouseButton.x, event.mouseButton.y);
                if (event.mouseButton.button == Mouse::Right)
                {
                    plane.zoomOut();
                    plane.setCenter(pos);
                }
                else if (event.mouseButton.button == Mouse::Left)
                {
                    plane.zoomIn();
                    plane.setCenter(pos);
                }
            }

            if (event.type == Event::MouseMoved)
                plane.setMouseLocation(Vector2i(event.mouseMove.x, event.mouseMove.y));
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
            window.close();

        plane.updateRender();
        plane.loadText(text);

        window.clear();
        window.draw(plane);
        window.draw(text);
        window.display();
    }
    return 0;
}