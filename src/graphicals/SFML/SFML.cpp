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
    while (this->_window.isOpen())
        this->_window.display();
}

extern "C"
{
    SFML *arcadeEntryPoint()
    {
        return new SFML;
    }
}
