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
}

void arcade::Snake::reset()
{
    arcade::Data &data = this->getData();

    this->_gameState = INITIAL_STATE;
    this->_startTime = std::chrono::steady_clock::now();
    this->_lastMove = this->_startTime;
    this->_currentTime = this->_startTime;
    this->_lastBoost = this->_startTime;
    this->_snakeLen = BASE_SNAKE_LEN;
    this->_direction = DRIGHT;
    data.getGameMap() = std::vector(MAPY, std::vector(MAPX, 0));
    data.getTexts().clear();
    data.getTexts().emplace_back(std::string("SNAKE"), 2, 2, 1);
    data.getTexts().emplace_back(std::string("Score :"), 0, 0, 1);
    data.getTexts().emplace_back(std::string("0"), 0, 0, 1);
    this->_snakeTiles = std::deque<SnakeTile>();
    this->_snakeTiles.emplace_back(std::pair(17, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(18, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(19, 15), this->_direction);
    this->_snakeTiles.emplace_back(std::pair(20, 15), this->_direction);
    this->drawSnake();
    this->_food = Food(data, 10, 15, this->_currentTime, AS::Food::FoodType::NORMAL);
    this->_bonusFood = Food(data, 3, 6, this->_currentTime, AS::Food::FoodType::BONUS);
    this->_moveInterval = BASE_SPEED;
}

void arcade::Snake::init_mapReferences(arcade::Data &data)
{
    this->addReference(AS::Chunk::EMPTY, "empty.png", '-', data);
    this->addReference(AS::Chunk::FOOD, "apple.png", 'F', data);
    this->addReference(AS::Chunk::BONUS_FOOD, "gold_apple.png", 'B', data);
    this->addReference(AS::Chunk::HEAD_UP, "head_up.png", 'o', data);
    this->addReference(AS::Chunk::HEAD_DOWN, "head_down.png", 'o', data);
    this->addReference(AS::Chunk::HEAD_RIGHT, "head_right.png", 'o', data);
    this->addReference(AS::Chunk::HEAD_LEFT, "head_left.png", 'o', data);
    this->addReference(AS::Chunk::TAIL_UP, "tail_up.png", '^', data);
    this->addReference(AS::Chunk::TAIL_DOWN, "tail_down.png", 'v', data);
    this->addReference(AS::Chunk::TAIL_RIGHT, "tail_right.png", '>', data);
    this->addReference(AS::Chunk::TAIL_LEFT, "tail_left.png", '<', data);
    this->addReference(AS::Chunk::BODY_HORIZONTAL, "body_horizontal.png", '#', data);
    this->addReference(AS::Chunk::BODY_VERTICAL, "body_vertical.png", '#', data);
    this->addReference(AS::Chunk::BODY_TOPLEFT, "body_topleft.png", '#', data);
    this->addReference(AS::Chunk::BODY_BOTTOMLEFT, "body_bottomleft.png", '#', data);
    this->addReference(AS::Chunk::BODY_TOPRIGHT, "body_topright.png", '#', data);
    this->addReference(AS::Chunk::BODY_BOTTOMRIGHT, "body_bottomright.png", '#', data);
}

void arcade::Snake::addReference(int label, std::string path, char symbol, Data &data)
{
    data.getMapReferences().emplace(label, std::pair<std::string, char>(std::string(ASSETS_PATH) + path, symbol));
}

void arcade::Snake::compute(std::queue<arcade::Event> &eventQueue)
{
    this->handleEvents(eventQueue);
    this->_currentTime = std::chrono::steady_clock::now();
    if (this->_gameState == arcade::Snake::GameState::RUNNING) {
        this->handleSpeed();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_lastMove).count() >= this->_moveInterval) {
            this->move();
            this->_lastMove = this->_currentTime;
            this->drawSnake();
        }
        this->handleBonusFood();
    }
    this->handleTexts();
}

void arcade::Snake::handleTexts()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();

    texts.clear();
    texts.emplace_back(std::string("SNAKE"), 10, 10, 20);
    if (this->_gameState == AS::GameState::OVER) {
        texts.emplace_back("GAME OVER!", 450, 350, 40);
        texts.emplace_back("(press any key to restart)", 450, 400, 20);
        texts.emplace_back("$-score:" + std::to_string(this->_snakeLen - BASE_SNAKE_LEN), 0, 0, 0);
    } else if (this->_gameState == AS::GameState::START) {
        texts.emplace_back("(press any key to start)", 450, 400, 20);
    } else {
        texts.emplace_back("Score: " + std::to_string(this->_snakeLen - BASE_SNAKE_LEN), 10, 40, 20);
        if (!this->_boost)
            this->handleTextBoost();
        this->_data.getTexts().push_back(Text("'R' to restart / arrows to move / esc to close", 50, 850, 20));
    }
}

void arcade::Snake::handleTextBoost()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();
    int cooldown = (BOOST_COOLDOWN / 1000) - std::chrono::duration_cast<std::chrono::seconds>(this->_currentTime - this->_lastBoost).count();

    if (cooldown > 0)
        texts.emplace_back("Boost: " + std::to_string(cooldown) + "s", 10, 60, 20);
    else
        texts.emplace_back("Boost: READY", 10, 60, 20);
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
    int chunkType;

    this->directionSwitch(pos, this->_direction);
    if (this->colision(pos)) {
        this->_gameState = arcade::Snake::GameState::OVER;
    }
    else {
        chunkType = this->getData().getGameMap()[pos.second][pos.first];
        if (chunkType == AS::Chunk::FOOD || chunkType == AS::Chunk::BONUS_FOOD) {
            eat = true;
            this->eat();
        }
        this->_snakeTiles.emplace_back(pos, this->_direction);
        this->setMapTile(this->_snakeTiles.front()._pos, AS::Chunk::EMPTY);
        this->_snakeTiles.pop_front();
        this->_snakeTiles.front()._direction = this->_snakeTiles[1]._direction;
        if (eat) {
            if (chunkType == AS::Chunk::BONUS_FOOD)
                this->_bonusFood = Food(this->getData(), this->_currentTime, AS::Food::FoodType::BONUS);
            else
                this->_food = Food(this->getData(), this->_currentTime, AS::Food::FoodType::NORMAL);
        }
    }
}

bool arcade::Snake::colision(std::pair<int, int> pos)
{
    if (pos.first >= MAPX || pos.first < 0 || pos.second >= MAPY || pos.second < 0 ||
        (this->getData().getGameMap()[pos.second][pos.first] != AS::Chunk::EMPTY &&
        this->getData().getGameMap()[pos.second][pos.first] != AS::Chunk::FOOD &&
        this->getData().getGameMap()[pos.second][pos.first] != AS::Chunk::BONUS_FOOD)) {
        return true;
    }
    return false;
}

void arcade::Snake::eventMoveSwitch(Event &event)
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
        case arcade::Event::Type::SPACE:
            this->boostSpeed();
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
        } else {
            if (eventQueue.front().getType() == arcade::Event::Type::R)
                this->reset();
            this->eventMoveSwitch(eventQueue.front());
        }
        eventQueue.pop();
    }
}

void arcade::Snake::drawSnakeHead(int i)
{
    AS::Chunk chunk;

    switch (this->_snakeTiles[i]._direction) {
        case DUP:
            chunk = AS::Chunk::HEAD_UP;
            break;
        case DDOWN:
            chunk = AS::Chunk::HEAD_DOWN;
            break;
        case DRIGHT:
            chunk = AS::Chunk::HEAD_RIGHT;
            break;
        default:
            chunk = AS::Chunk::HEAD_LEFT;
            break;
        }
    this->setMapTile(this->_snakeTiles[i]._pos, chunk);
}

void arcade::Snake::drawSnakeTail(int i)
{
    AS::Chunk chunk;

    switch (this->_snakeTiles[i]._direction) {
        case DUP:
            chunk = AS::Chunk::TAIL_DOWN;
            break;
        case DDOWN:
            chunk = AS::Chunk::TAIL_UP;
            break;
        case DRIGHT:
            chunk = AS::Chunk::TAIL_LEFT;
            break;
        default:
            chunk = AS::Chunk::TAIL_RIGHT;
            break;
        }
    this->setMapTile(this->_snakeTiles[i]._pos, chunk);
}

void arcade::Snake::drawSnakeBody(int i)
{
    AS::Chunk chunk;

    if ((this->_snakeTiles[i]._direction == DUP && this->_snakeTiles[i + 1]._direction == DUP) ||
        (this->_snakeTiles[i]._direction == DDOWN && this->_snakeTiles[i + 1]._direction == DDOWN))
        chunk = AS::Chunk::BODY_VERTICAL;
    else if ((this->_snakeTiles[i]._direction == DRIGHT && this->_snakeTiles[i + 1]._direction == DUP) ||
        (this->_snakeTiles[i]._direction == DDOWN && this->_snakeTiles[i + 1]._direction == DLEFT))
        chunk = AS::Chunk::BODY_TOPLEFT;
    else if ((this->_snakeTiles[i]._direction == DLEFT && this->_snakeTiles[i + 1]._direction == DUP) ||
        (this->_snakeTiles[i]._direction == DDOWN && this->_snakeTiles[i + 1]._direction == DRIGHT))
        chunk = AS::Chunk::BODY_TOPRIGHT;
    else if ((this->_snakeTiles[i]._direction == DRIGHT && this->_snakeTiles[i + 1]._direction == DDOWN) ||
        (this->_snakeTiles[i]._direction == DUP && this->_snakeTiles[i + 1]._direction == DLEFT))
        chunk = AS::Chunk::BODY_BOTTOMLEFT;
    else if ((this->_snakeTiles[i]._direction == DLEFT && this->_snakeTiles[i + 1]._direction == DDOWN) ||
        (this->_snakeTiles[i]._direction == DRIGHT && this->_snakeTiles[i + 1]._direction == DUP) ||
        (this->_snakeTiles[i]._direction == DUP && this->_snakeTiles[i + 1]._direction == DRIGHT))
        chunk = AS::Chunk::BODY_BOTTOMRIGHT;
    else
        chunk = AS::Chunk::BODY_HORIZONTAL;
    this->setMapTile(this->_snakeTiles[i]._pos, chunk);
}

void arcade::Snake::drawSnake()
{
    for (int i = 0; i < this->_snakeLen; i++) {
        if (i == this->_snakeLen - 1) {
            this->drawSnakeHead(i);
        } else if (i == 0) {
            this->drawSnakeTail(i);
        } else {
           this->drawSnakeBody(i);
        }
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
    if (this->_moveInterval > ACCELERATION)
        this->_moveInterval -= ACCELERATION;
    this->_snakeTiles.emplace_front(pos, direction);
    this->setMapTile(pos, AS::Chunk::BODY_BOTTOMLEFT);
    this->_snakeLen++;
}

void arcade::Snake::handleBonusFood()
{
    if (std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_bonusFood.getSpawnTime()).count() > BONUS_FOOD_LIFETIME) {
        this->getData().setGameMapCell(this->_bonusFood.getPos().first, this->_bonusFood.getPos().second, AS::Chunk::EMPTY);
        this->_bonusFood = Food(this->getData(), this->_currentTime, AS::Food::FoodType::BONUS);
    }
}

void arcade::Snake::handleSpeed()
{
    if (this->_boost &&
        std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_lastBoost).count() > BOOST_DURATION) {
        this->_boost = false;
        this->_moveInterval += BOOST_SPEED_INCREASE;
    }
}

void arcade::Snake::boostSpeed()
{
    if (std::chrono::duration_cast<std::chrono::milliseconds>(this->_currentTime - this->_lastBoost).count() > BOOST_COOLDOWN) {
        this->_lastBoost = this->_currentTime;
        this->_moveInterval -= BOOST_SPEED_INCREASE;
        this->_boost = true;
    }
}

arcade::Snake::SnakeTile::SnakeTile(int x, int y, AS::Direction direction) :
_pos(x, y),
_direction(direction)
{
}

arcade::Snake::SnakeTile::SnakeTile(std::pair<int, int> pos, AS::Direction direction) :
_pos(pos),
_direction(direction)
{
}

arcade::Snake::Food::Food() :
_pos(-1, -1)
{
}

arcade::Snake::Food::Food(Data &data, std::chrono::steady_clock::time_point time, AS::Food::FoodType type) :
_pos(-1, -1),
_spawnTime(time),
_type(type)
{
    RandGen rg;

    while (this->_pos.first == -1 || data.getGameMap()[this->_pos.second][this->_pos.first] != AS::Chunk::EMPTY) {
        this->_pos.first = rg.get<size_t>(0, MAPX - 1);
        this->_pos.second = rg.get<size_t>(0, MAPY - 1);
    }
    if (type == AS::Food::FoodType::BONUS)
        data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::BONUS_FOOD);
    else
        data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::FOOD);
}

arcade::Snake::Food::Food(Data &data, int x, int y, std::chrono::steady_clock::time_point time, AS::Food::FoodType type) :
_pos(x, y),
_spawnTime(time),
_type(type)
{
    if (type == AS::Food::FoodType::BONUS)
        data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::BONUS_FOOD);
    else
        data.setGameMapCell(this->_pos.first, this->_pos.second, AS::Chunk::FOOD);
}

std::chrono::steady_clock::time_point arcade::Snake::Food::getSpawnTime() const
{
    return this->_spawnTime;
}

std::pair<int, int> &arcade::Snake::Food::getPos()
{
    return this->_pos;
}


extern "C"
{
    bool isGame()
    {
        return true;
    }

    arcade::IGame *getLibEntryPoint()
    {
        return new arcade::Snake;
    }
}
