/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#include "graphicals/SFML/SFML.hpp"

const std::unordered_map<sf::Keyboard::Key, arcade::Event::Type> arcade::SFML::_eventMap = {
    {sf::Keyboard::Key::A, Event::Type::A},
    {sf::Keyboard::Key::B, Event::Type::B},
    {sf::Keyboard::Key::C, Event::Type::C},
    {sf::Keyboard::Key::D, Event::Type::D},
    {sf::Keyboard::Key::E, Event::Type::E},
    {sf::Keyboard::Key::F, Event::Type::F},
    {sf::Keyboard::Key::G, Event::Type::G},
    {sf::Keyboard::Key::H, Event::Type::H},
    {sf::Keyboard::Key::I, Event::Type::I},
    {sf::Keyboard::Key::J, Event::Type::J},
    {sf::Keyboard::Key::K, Event::Type::K},
    {sf::Keyboard::Key::L, Event::Type::L},
    {sf::Keyboard::Key::M, Event::Type::M},
    {sf::Keyboard::Key::N, Event::Type::N},
    {sf::Keyboard::Key::O, Event::Type::O},
    {sf::Keyboard::Key::P, Event::Type::P},
    {sf::Keyboard::Key::Q, Event::Type::Q},
    {sf::Keyboard::Key::R, Event::Type::R},
    {sf::Keyboard::Key::S, Event::Type::S},
    {sf::Keyboard::Key::T, Event::Type::T},
    {sf::Keyboard::Key::U, Event::Type::U},
    {sf::Keyboard::Key::V, Event::Type::V},
    {sf::Keyboard::Key::W, Event::Type::W},
    {sf::Keyboard::Key::X, Event::Type::X},
    {sf::Keyboard::Key::Y, Event::Type::Y},
    {sf::Keyboard::Key::Z, Event::Type::Z},
    {sf::Keyboard::Key::Up, Event::Type::UP},
    {sf::Keyboard::Key::Down, Event::Type::DOWN},
    {sf::Keyboard::Key::Left, Event::Type::LEFT},
    {sf::Keyboard::Key::Right, Event::Type::RIGHT},
    {sf::Keyboard::Key::LShift, Event::Type::SHIFT},
    {sf::Keyboard::Key::LControl, Event::Type::CTRL},
    {sf::Keyboard::Key::Tab, Event::Type::TAB},
    {sf::Keyboard::Key::Escape, Event::Type::ESCAPE},
    {sf::Keyboard::Key::Enter, Event::Type::ENTER},
    {sf::Keyboard::Key::Space, Event::Type::SPACE},
    {sf::Keyboard::Key::Delete, Event::Type::DEL}
};

arcade::SFML::SFML():
    _window(sf::VideoMode(800, 600), "SFML")
{
    this->_window.setFramerateLimit(60);
}

void arcade::SFML::display(Data &data)
{
    (void)data;
}

void arcade::SFML::catchEvent(Data &data)
{
    sf::Event event;
    std::unordered_map<sf::Keyboard::Key, arcade::Event::Type>::const_iterator it;

    while (this->_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            this->_window.close();
            data.getEventsQueue().push(Event(Event::Type::WINDOW_CLOSED));
            return;
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left)
                data.getEventsQueue().push(Event(Event::Type::MOUSE_LEFT_CLICK));
            else if (event.mouseButton.button == sf::Mouse::Left)
                data.getEventsQueue().push(Event(Event::Type::MOUSE_RIGHT_CLICK));
            else
                data.getEventsQueue().push(Event(Event::Type::UNKNOWN));
        } else if (event.type == sf::Event::KeyPressed) {
            it = this->_eventMap.find(event.key.code);
            if (it != this->_eventMap.end())
                data.getEventsQueue().push(Event(this->_eventMap.at(event.key.code)));
            else
                data.getEventsQueue().push(Event(Event::Type::UNKNOWN));
        } else
            data.getEventsQueue().push(Event(Event::Type::UNKNOWN));
    }
}

extern "C"
{
    arcade::IGraphical *arcadeEntryPoint()
    {
        return new arcade::SFML;
    }
}
