/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#include "graphicals/SFML/SFML.hpp"
#include <iostream>

arcade::SFML::SFML():
    _window(sf::VideoMode(800, 600), "SFML")
{
    this->_window.setFramerateLimit(60);
}

void arcade::SFML::display(Data &data)
{
    (void)data;
}

void arcade::SFML::catchEvent(std::queue<arcade::Event> &eventQueue)
{
    (void)eventQueue;
}

extern "C"
{
    std::string *getLibType()
    {
        return new std::string("graphical");
    }

    arcade::IGraphical *arcadeEntryPoint()
    {
        return new arcade::SFML;
    }
}
