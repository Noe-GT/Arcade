/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "games/snake/Snake.hpp"

arcade::Snake::Snake()
{
    // std::vector<std::vector<int>> &gMap = this->getData().getGameMap();
    // gMap = std::vector(30, std::vector(40, 0));
    // this->getData().displayGameMap();
}

void arcade::Snake::compute(std::queue<arcade::Event> &eventQueue)
{
    (void)eventQueue;
}

extern "C"
{
    std::string *getLibType()
    {
        return new std::string("game");
    }

    arcade::IGame *arcadeEntryPoint()
    {
        return new arcade::Snake;
    }
}
