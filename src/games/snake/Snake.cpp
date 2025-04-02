/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "games/snake/Snake.hpp"

arcade::Snake::Snake()
{
    this->init_mapReferences(this->getData());
    this->reset();
    this->setMetadata();
}

void arcade::Snake::reset()
{
    arcade::Data &data = this->getData();

    this->_gameState = INITIAL_STATE;
    this->_startTime = std::chrono::steady_clock::now();
    this->_timeRef = this->_startTime;
    this->_currentTime = this->_startTime;
    this->_snakeLen = BASE_SNAKE_LEN;
    this->_direction = DRIGHT;
    data.getGameMap() = std::vector(MAPY, std::vector(MAPX, 0));
    data.getTexts().clear();
    data.getTexts().emplace_back(std::string("SNAKE"), 0, 0, 1);
    data.getTexts().emplace_back(std::string("Score :"), 0, 0, 1);
    data.getTexts().emplace_back(std::string("0"), 0, 0, 1);
    this->_snakeTiles = std::deque<SnakeTile>();
    this->_snakeTiles.emplace_back(std::pair(17, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(18, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(19, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(20, 15), this->_direction);
    this->drawSnake();
    this->_food = Food(data, 10, 15);
}

void arcade::Snake::init_mapReferences(arcade::Data &data)
{
    std::map<int, std::pair<std::string, char>> &refs = data.getMapReferences();

    refs.emplace(AS::Chunk::EMPTY, std::pair<std::string, char>("empty.png", '-'));
    refs.emplace(AS::Chunk::FOOD, std::pair<std::string, char>("apple.png", 'F'));
    refs.emplace(AS::Chunk::HEAD_UP, std::pair<std::string, char>("head_up.png", 'o'));
    refs.emplace(AS::Chunk::HEAD_DOWN, std::pair<std::string, char>("head_down.png", 'o'));
    refs.emplace(AS::Chunk::HEAD_RIGHT, std::pair<std::string, char>("head_right.png", 'o'));
    refs.emplace(AS::Chunk::HEAD_LEFT, std::pair<std::string, char>("head_left.png", 'o'));
    refs.emplace(AS::Chunk::TAIL_UP, std::pair<std::string, char>("tail_up.png", '#'));
    refs.emplace(AS::Chunk::TAIL_DOWN, std::pair<std::string, char>("tail_down.png", '#'));
    refs.emplace(AS::Chunk::TAIL_RIGHT, std::pair<std::string, char>("tail_right.png", '#'));
    refs.emplace(AS::Chunk::TAIL_LEFT, std::pair<std::string, char>("tail_left.png", '#'));
    refs.emplace(AS::Chunk::BODY_VERTICAL, std::pair<std::string, char>("body_horizontal.png", '#'));
    refs.emplace(AS::Chunk::BODY_HORIZONTAL, std::pair<std::string, char>("body_topleft.png", '#'));
    refs.emplace(AS::Chunk::BODY_TOPRIGHT, std::pair<std::string, char>("body_bottomleft.png", '#'));
    refs.emplace(AS::Chunk::BODY_BOTTOMRIGHT, std::pair<std::string, char>("body_vertical.png", '#'));
    refs.emplace(AS::Chunk::BODY_TOPLEFT, std::pair<std::string, char>("body_topright.png", '#'));
    refs.emplace(AS::Chunk::BODY_BOTTOMLEFT, std::pair<std::string, char>("body_bottomright.png", '#'));
}

void arcade::Snake::compute(std::queue<arcade::Event> &eventQueue)
{
    this->handleEvents(eventQueue);
    this->_currentTime = std::chrono::steady_clock::now();
    if (this->_gameState == arcade::Snake::GameState::RUNNING &&
        std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_timeRef).count() >= 200) {
        this->move();
        this->_timeRef = this->_currentTime;
    }
    this->handleTexts();
}

void arcade::Snake::handleTexts()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();

    texts.clear();
    texts.emplace_back(std::string("SNAKE"), 0, 0, 1);
    if (this->_gameState == AS::GameState::OVER) {
        texts.emplace_back("GAME OVER!", 0, 0, 1);
        texts.emplace_back("(press any key to restart)", 0, 0, 1);
    } else if (this->_gameState == AS::GameState::START) {
        texts.emplace_back("(press any key to start)", 0, 0, 1);
    } else {
        texts.emplace_back(std::string("Score :"), 0, 0, 1);
        texts.emplace_back(std::to_string(this->_snakeLen - BASE_SNAKE_LEN), 0, 0, 1);
    }
}

void arcade::Snake::directionSwitch(std::pair<int, int> &pos, arcade::Snake::Direction direct)
{
    switch (direct) {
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
}

void arcade::Snake::move()
{
    std::pair<int, int> pos = this->_snakeTiles.back()._pos;
    bool eat = false;

    this->directionSwitch(pos, this->_direction);
    if (this->colision(pos)) {
        this->_gameState = arcade::Snake::GameState::OVER;
    }
    else {
        if (this->getData().getGameMap()[pos.second][pos.first] == AS::Chunk::FOOD) {
            eat = true;
            this->eat();
        }
        this->_snakeTiles.emplace_back(pos, this->_direction);
        this->setMapTile(pos, AS::Chunk::BODY_BOTTOMLEFT);
        this->setMapTile(this->_snakeTiles.front()._pos, AS::Chunk::EMPTY);
        this->_snakeTiles.pop_front();
        if (eat) {
            this->_food = Food(this->getData());
        }
    }
}

bool arcade::Snake::colision(std::pair<int, int> pos)
{
    if (pos.first >= MAPX || pos.first < 0 || pos.second >= MAPY || pos.second < 0 ||
        (this->getData().getGameMap()[pos.second][pos.first] != AS::Chunk::EMPTY &&
        this->getData().getGameMap()[pos.second][pos.first] != AS::Chunk::FOOD)) {
        return true;
    }
    return false;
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
        if (this->_gameState == AS::GameState::START) {
            if (eventQueue.front().getType() != arcade::Event::Type::ESCAPE)
                this->_gameState = AS::GameState::RUNNING;
        } else if (this->_gameState == AS::GameState::OVER) {
            if (eventQueue.front().getType() != arcade::Event::Type::ESCAPE)
                this->reset();
        } else
            this->eventSwitch(eventQueue.front());
        eventQueue.pop();
    }
}

void arcade::Snake::drawSnake()
{
    for (int i = 0; i < this->_snakeLen; i++) {
        this->setMapTile(this->_snakeTiles.front()._pos, AS::Chunk::BODY_BOTTOMLEFT);
        this->_snakeTiles.push_back(this->_snakeTiles.front());
        this->_snakeTiles.pop_front();
    }
}

void arcade::Snake::setMapTile(std::pair<int, int> pos, AS::Chunk label)
{
    this->getData().setGameMapCell(pos.first, pos.second, label);
}

int arcade::Snake::getMapTile(std::pair<int, int> pos)
{
    return this->getData().getGameMap()[pos.second][pos.first];
}

std::pair<int, int> arcade::Snake::elongateSnakeX(arcade::Snake::Direction direct, std::pair<int, int> pos)
{
    if (direct == DRIGHT) {
        pos.first++;
        if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
            return pos;
        pos.first--;
    } else if (direct == DLEFT) {
        pos.first--;
        if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
            return pos;
        pos.first++;
    }
    pos.second++;
    if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
        return pos;
    pos.second -= 2;
    if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
        return pos;
    pos.second++;
    return pos;
}

std::pair<int, int> arcade::Snake::elongateSnakeY(arcade::Snake::Direction direct, std::pair<int, int> pos)
{
    if (direct == DUP) {
        pos.second++;
        if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
            return pos;
        pos.second--;
    } else if (direct == DDOWN) {
        pos.second--;
        if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
            return pos;
        pos.second++;
    }
    pos.first++;
    if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
        return pos;
    pos.first -= 2;
    if (!this->colision(pos) && this->getMapTile(pos) == AS::Chunk::EMPTY)
        return pos ;
    pos.first++;
    return pos;
}

void arcade::Snake::eat()
{
    std::pair<int, int> pos = this->_snakeTiles.front()._pos;
    arcade::Snake::Direction &direction = this->_snakeTiles.front()._direction;

    if (direction == DRIGHT || direction == DLEFT)
        pos = this->elongateSnakeX(direction, pos);
    else
        pos = this->elongateSnakeY(direction, pos);
    if (pos == this->_snakeTiles.front()._pos)
        return;
    this->_snakeTiles.emplace_front(pos, direction);
    this->setMapTile(pos, AS::Chunk::BODY_BOTTOMLEFT);
    this->_snakeLen++;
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
    while (this->_pos.first == -1 || data.getGameMap()[this->_pos.second][this->_pos.first] != AS::Chunk::EMPTY) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disx(0, MAPX - 1);
        std::uniform_int_distribution<> disy(0, MAPY - 1);

        this->_pos.first = disx(gen);
        this->_pos.second = disy(gen);
    }
    data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::FOOD);
}

arcade::Snake::Food::Food(Data &data, int x, int y) :
_pos(x, y)
{
    data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::FOOD);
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
