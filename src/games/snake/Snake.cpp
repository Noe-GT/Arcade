/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "games/snake/Snake.hpp"

arcade::Snake::Snake()
{
    this->setMetadata();
    // std::vector<std::vector<int>> &gMap = this->getData().getGameMap();
    // gMap = std::vector(30, std::vector(40, 0));
    // this->getData().displayGameMap();
}

void arcade::Snake::compute(std::queue<arcade::Event> &eventQueue)
{
    (void)eventQueue;
}

std::unique_ptr<arcade::metadata::metadata_t> &arcade::Snake::getMetadata()
{
    return this->_metadata;
}

void arcade::Snake::setMetadata()
{
    this->_metadata = std::make_unique<metadata::metadata_t>();
    this->_metadata->libName = "arcade_snake.so";
    this->_metadata->name = "Snake";
    this->_metadata->type = arcade::metadata::GAME;
    this->_metadata->matrixWidth = 30;
    this->_metadata->matrixHeight = 30;
}

extern "C"
{
    arcade::metadata::metadata_t *getLibMetadata()
    {
        arcade::Snake tmp;

        return new arcade::metadata::metadata_t(*tmp.getMetadata());
    }

    arcade::IGame *getLibEntryPoint()
    {
        return new arcade::Snake;
    }
}
