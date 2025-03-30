/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "games/snake/Snake.hpp"

arcade::Snake::Snake() :
arcade::AGame(),
_snakeTiles(),
_headPos(20, 15),
_direction(DRIGHT),
_snakeLen(4),
_startTime(std::chrono::steady_clock::now()),
_timeRef(this->_startTime),
_currentTime(this->_startTime),
_gameState(arcade::Snake::GameState::RUNNING),
_food()
{
    arcade::Data &data = this->getData();
    data.setGameMap(std::vector(MAPY, std::vector(MAPX, 0)));
    this->_food = Food(data, 10, 15);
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

void arcade::Snake::eventSwitch(Event &event)
{
    switch (event.getType())
    {
        case arcade::Event::Type::UP:
            if (this->_direction != DDOWN)
                this->_direction = DUP;
            break;
        case arcade::Event::Type::DOWN:
            if (this->_direction != DUP)
                this->_direction = DDOWN;
            break;
        case arcade::Event::Type::RIGHT:
            if (this->_direction != DLEFT)
                this->_direction = DRIGHT;
            break;
        case arcade::Event::Type::LEFT:
            if (this->_direction != DRIGHT)
                this->_direction = DLEFT;
            break;
        default:
            break;
    }
}

void arcade::Snake::handleEvents(std::queue<arcade::Event> &eventQueue)
{
    while (!eventQueue.empty()) {
        this->eventSwitch(eventQueue.front());
        eventQueue.pop();
    }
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

arcade::Snake::Food::Food() :
_pos(-1, -1)
{
}

arcade::Snake::Food::Food(Data &data) :
_pos(-1, -1)
{
    while (this->_pos.first != -1 && data.getGameMap()[this->_pos.second][this->_pos.first] != 0) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disx(0, MAPX);
        std::uniform_int_distribution<> disy(0, MAPY);

        this->_pos.first = disx(gen);
        this->_pos.second = disy(gen);
    }
    data.setGameMapCell(this->_pos.first, this->_pos.second, 2);
}

arcade::Snake::Food::Food(Data &data, int x, int y) :
_pos(x, y)
{
    printf("x : %d / y : %d\n", this->_pos.first, this->_pos.second);
    data.setGameMapCell(this->_pos.first, this->_pos.second, 2);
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
