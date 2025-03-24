/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#include "graphicals/SFML/SFML.hpp"
#include <iostream>

SFML::SFML():
    _window(sf::VideoMode(800, 600), "SFML")
{
    this->_window.setFramerateLimit(60);
}

void SFML::runWindow()
{
    sf::Event event;
    while (this->_window.isOpen()) {
        while (this->_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code ==
                sf::Keyboard::Escape))
                this->_window.close();
        }
        this->_window.display();
    }
}

extern "C"
{
    SFML *arcadeEntryPoint()
    {
        return new SFML;
    }
}
