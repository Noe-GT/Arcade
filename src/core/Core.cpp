/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "core/Core.hpp"

arcade::Core::Core(const std::string &graphicalLib)
{
    this->_graphLoader = std::make_unique<DLLoader>(graphicalLib);
    this->_graphical.reset(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
    this->_gameLoader = std::make_unique<DLLoader>("lib/arcade_minesweeper.so");
    this->_game.reset(this->_gameLoader->getInstance<IGame>("getLibEntryPoint"));

    // this->_game->compute(this->_eventQueue);
}

std::unique_ptr<arcade::IGame> &arcade::Core::getGame()
{
    return this->_game;
}

std::unique_ptr<arcade::IGraphical> &arcade::Core::getGraphical()
{
    return this->_graphical;
}

std::queue<arcade::Event> &arcade::Core::getEventQueue()
{
    return this->_eventQueue;
}

void arcade::Core::run()
{
    std::queue<arcade::Event> events = this->getEventQueue();

    while (1) {
        this->_graphical->display(this->_game->getData());
        this->_game->compute(events);
        this->_graphical->catchEvent(events);
        if (!events.empty() && events.front().getType() == arcade::Event::Type::WINDOW_CLOSED)
            return;
    }
}