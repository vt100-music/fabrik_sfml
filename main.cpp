#include <iostream>
#include <SFML/Graphics.hpp>
#include <memory>
#include "Limb.h"

int main() {
    // First thing, whatever boiler plate with need for SMFT to draw stuff
    const uint width = 2000;
    const uint height = 1000;
    const sf::Vector2u windowSize = {width, height};
    sf::RenderWindow window(sf::VideoMode(windowSize), "fabrik_1", sf::Style::Titlebar | sf::Style::Close);

    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);


    Limb local_limb({width*.5, height}, window);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent()) {
            // Window closed or escape key pressed: exit
            if (event->is<sf::Event::Closed>() ||
                (event->is<sf::Event::KeyPressed>() &&
                 event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Escape))
            {
                window.close();
                break;
            }
        }
        //window.clear(sf::Color::White);
        sf::Vector2i mousePosWindow = sf::Mouse::getPosition(window);
        local_limb.target = sf::Vector2f(mousePosWindow.x, mousePosWindow.y);
        window.clear();
        local_limb.Update();
        local_limb.Display(window);
        window.display();

    }
    return 0;
}