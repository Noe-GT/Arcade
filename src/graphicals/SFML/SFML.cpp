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

void SFML::display(Data &data)
{
    (void)data;
}

void SFML::catchEvent(Data &data)
{
    (void)data;
}

extern "C"
{
    IGraphical *arcadeEntryPoint()
    {
        return new SFML;
    }
}
