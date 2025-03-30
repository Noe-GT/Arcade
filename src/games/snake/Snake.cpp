/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "games/snake/Snake.hpp"

arcade::Snake::Snake() :
_snakeTiles(),
_headPos(20, 15),
_direction(DRIGHT),
_snakeLen(4),
_startTime(std::chrono::steady_clock::now()),
_timeRef(this->_startTime),
_currentTime(this->_startTime),
_gameState(arcade::Snake::GameState::RUNNING)
{
    arcade::Data &data = this->getData();
    data.setGameMap(std::vector(MAPY, std::vector(MAPX, 0)));
    _snakeTiles.emplace(std::pair(17, 15), this->_direction);
    _snakeTiles.emplace(std::pair(18, 15), this->_direction);
    _snakeTiles.emplace(std::pair(19, 15), this->_direction);
    _snakeTiles.emplace(std::pair(20, 15), this->_direction);
    this->drawSnake();
}

void arcade::Snake::compute(std::queue<arcade::Event> &eventQueue)
{
    this->handleEvents(eventQueue);
    this->_currentTime = std::chrono::steady_clock::now();
    if (this->_gameState == arcade::Snake::GameState::RUNNING &&
        std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_timeRef).count() >= 500) {
        this->move();
        this->_timeRef = this->_currentTime;
    }
    // this->move();
}

void arcade::Snake::move()
{
    std::pair<int, int> pos = this->_snakeTiles.back()._pos;

    switch (this->_direction) {
        case DUP:
            pos.second--;
            break;
        case DDOWN:
            pos.second++;
            break;
        case DLEFT:
            pos.first--;
            break;
        default:
            pos.first++;
            break;
    }
    if (pos.first >= MAPX || pos.first < 0 ||
        pos.second >= MAPY || pos.second < 0)
        this->_gameState = arcade::Snake::GameState::OVER;
    else {
        this->_snakeTiles.emplace(pos, this->_direction);
        this->setTile(pos, 1);
        this->setTile(this->_snakeTiles.front()._pos, 0);
        this->_snakeTiles.pop();
    }
}

void arcade::Snake::handleEvents(std::queue<arcade::Event> &eventQueue)
{
    (void)eventQueue;
}

void arcade::Snake::drawSnake()
{
    for (int i = 0; i < this->_snakeLen; i++) {
        this->setTile(this->_snakeTiles.front()._pos, 1);
        this->_snakeTiles.push(this->_snakeTiles.front());
        this->_snakeTiles.pop();
    }
}

void arcade::Snake::setTile(std::pair<int, int> pos, int label)
{
    this->getData().setGameMapCell(pos.first, pos.second, label);
}

arcade::Snake::SnakeTile::SnakeTile(int x, int y, arcade::Snake::Direction direction) :
_pos(x, y),
_direction(direction)
{
}

arcade::Snake::SnakeTile::SnakeTile(std::pair<int, int> pos, arcade::Snake::Direction direction) :
_pos(pos),
_direction(direction)
{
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
