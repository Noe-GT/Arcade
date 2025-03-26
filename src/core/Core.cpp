/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "core/Core.hpp"

arcade::Core::Core(const std::string &graphicalLib)
{
    this->_loader = std::make_unique<DLLoader>(graphicalLib);
    this->_graphical.reset(this->_loader->getInstance<IGraphical>("arcadeEntryPoint"));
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
    // while (1) {
    //     this->_graphical->catchEvent(data);
    //     this->_graphical->display(data);
    // }
}