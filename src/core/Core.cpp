/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "core/Core.hpp"

Core::Core(const std::string &graphicalLib)
{
    DLLoader loader(graphicalLib);

    this->_graphical.reset(loader.getInstance<IGraphical>("arcadeEntryPoint"));
}

std::unique_ptr<IGame> &Core::getGame()
{
    return this->_game;
}

std::unique_ptr<IGraphical> &Core::getGraphical()
{
    return this->_graphical;
}
