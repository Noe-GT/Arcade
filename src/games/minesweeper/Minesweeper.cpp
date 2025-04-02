/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include "games/minesweeper/Minesweeper.hpp"

arcade::Minesweeper::Tile::Tile(TileId id):
    _id(id),
    _revealed(false),
    _flaged(false)
{
}

arcade::Minesweeper::Tile::TileId arcade::Minesweeper::Tile::getId() const
{
    return this->_id;
}

bool arcade::Minesweeper::Tile::isRevealed() const
{
    return this->_revealed;
}

void arcade::Minesweeper::Tile::reveal()
{
    this->_revealed = true;
}

bool arcade::Minesweeper::Tile::isFlaged() const
{
    return this->_flaged;
}

void arcade::Minesweeper::Tile::flag(bool status)
{
    this->_flaged = status;
}

void arcade::Minesweeper::Tile::resetId(TileId newId)
{
    this->_id = newId;
}

arcade::Minesweeper::Minesweeper():
    _nbBombs(40)
{
    this->setMetadata();
    this->setGame();
}

void arcade::Minesweeper::setMetadata()
{
    this->_metadata = std::make_unique<metadata::metadata_t>();
    this->_metadata->libName = "arcade_minesweeper.so";
    this->_metadata->name = "MineSweeper";
    this->_metadata->type = arcade::metadata::GAME;
    this->_metadata->matrixWidth = 20;
    this->_metadata->matrixHeight = 15;
}

void arcade::Minesweeper::setGame()
{
    this->_bombsLeft = this->_nbBombs;
    this->_score = 0;
    this->_timer = std::chrono::high_resolution_clock::now();
    this->_status = PLAYING;
    this->_firstMove = true;
    this->initData();
    this->initMap();
}

void arcade::Minesweeper::initData()
{
    // set matrix
    std::vector<std::vector<int>> &gameMap = this->_data.getGameMap();

    // clear the map if it was already initialized
    for (size_t i = 0; i < gameMap.size(); i++)
        gameMap[i].clear();
    gameMap.clear();
    gameMap.resize(this->_metadata->matrixHeight);
    for (size_t i = 0; i < this->_metadata->matrixHeight; i++)
        gameMap[i].resize(this->_metadata->matrixWidth, -1);

    // set dict
    std::map<int, std::pair<std::string, char>> &mapReferences = this->_data.getMapReferences();

    mapReferences[-1] = std::make_pair<std::string, char>("assets/games/minesweeper/hidden.png", '$');
    mapReferences[0] = std::make_pair<std::string, char>("assets/games/minesweeper/0.png", '0');
    mapReferences[1] = std::make_pair<std::string, char>("assets/games/minesweeper/1.png", '1');
    mapReferences[2] = std::make_pair<std::string, char>("assets/games/minesweeper/2.png", '2');
    mapReferences[3] = std::make_pair<std::string, char>("assets/games/minesweeper/3.png", '3');
    mapReferences[4] = std::make_pair<std::string, char>("assets/games/minesweeper/4.png", '4');
    mapReferences[5] = std::make_pair<std::string, char>("assets/games/minesweeper/5.png", '5');
    mapReferences[6] = std::make_pair<std::string, char>("assets/games/minesweeper/6.png", '6');
    mapReferences[7] = std::make_pair<std::string, char>("assets/games/minesweeper/7.png", '7');
    mapReferences[8] = std::make_pair<std::string, char>("assets/games/minesweeper/8.png", '8');
    mapReferences[9] = std::make_pair<std::string, char>("assets/games/minesweeper/bomb.png", 'X');
    mapReferences[10] = std::make_pair<std::string, char>("assets/games/minesweeper/flag.png", 'F');
    mapReferences[11] = std::make_pair<std::string, char>("assets/games/minesweeper/current_bomb.png", 'X');
}

void arcade::Minesweeper::initMap()
{
    RandGen gen;
    size_t x;
    size_t y;

    // clear the map if it was already initialized
    for (size_t i = 0; i < this->_map.size(); i++)
        this->_map[i].clear();
    this->_map.clear();
    this->_map.resize(this->_metadata->matrixHeight);
    // fill the map with 0
    for (size_t i = 0; i < this->_metadata->matrixHeight; i++)
        this->_map[i].resize(this->_metadata->matrixWidth, Tile(Tile::N0));
    for (size_t i = 0; i < this->_nbBombs; i++) {
        do {
            x = gen.get<size_t>(0, this->_metadata->matrixWidth - 1);
            y = gen.get<size_t>(0, this->_metadata->matrixHeight - 1);
        } while (this->getTile(x, y).getId() == Tile::BOMB);
        this->getTile(x, y).resetId(Tile::BOMB);
        // increments the values around the tile (which is set as a bomb) ignoring the bombs
        this->iterAround(x, y,
            std::function<void(size_t, size_t)>(
                [this](size_t x, size_t y) -> void
                {
                    if (this->getTile(x, y).getId() != Tile::TileId::BOMB && this->getTile(x, y).getId() != Tile::TileId::N8)
                        this->getTile(x, y).resetId(static_cast<Tile::TileId>(this->getTile(x, y).getId() + 1));
                }
            )
        );
    }
}

void arcade::Minesweeper::refreshMapData(size_t x, size_t y)
{
    if (this->getTile(x, y).isRevealed())
        this->_data.setGameMapCell(x, y, this->getTile(x, y).getId());
    else if (this->getTile(x, y).isFlaged())
        this->_data.setGameMapCell(x, y, 10);
    else
        this->_data.setGameMapCell(x, y, -1);
}

void arcade::Minesweeper::mine(std::pair<int, int> mousePos)
{
    std::optional<std::pair<size_t, size_t>> tileCoords = this->getTilePosFromMouseClick(mousePos);
    std::function<void(size_t, size_t)> revealTiles;

    if (tileCoords != std::nullopt) {
        if (this->_firstMove)
            this->firstMoveManager(tileCoords->first, tileCoords->second);
        if (!this->getTile(tileCoords->first, tileCoords->second).isFlaged() &&
            !this->getTile(tileCoords->first, tileCoords->second).isRevealed()) {
            this->getTile(tileCoords->first, tileCoords->second).reveal();
            this->refreshMapData(tileCoords->first, tileCoords->second);
            // function to reveal a tile and reveal around tiles if the tile is 0
            revealTiles =
                [this, &revealTiles](size_t x, size_t y) -> void
                {
                    if (!this->getTile(x, y).isRevealed()) {
                        if (this->getTile(x, y).isFlaged()) {
                            this->getTile(x, y).flag(false);
                            this->_bombsLeft++;
                        }
                        this->getTile(x, y).reveal();
                        this->refreshMapData(x, y);
                        this->_score++;
                        if (this->getTile(x, y).getId() == Tile::N0)
                            this->iterAround(x, y, revealTiles);
                    }
                };
            // case when the revealed tile is 0 (all the around tiles are revealed)
            if (this->getTile(tileCoords->first, tileCoords->second).getId() == Tile::N0) {
                this->_score++;
                this->iterAround(tileCoords->first, tileCoords->second, revealTiles);
            } else if (this->getTile(tileCoords->first, tileCoords->second).getId() == Tile::BOMB) {
                this->_status = LOSE;
                this->_data.setGameMapCell(tileCoords->first, tileCoords->second, 11);
                this->revealMines();
            }
            // check if one of the around tile of the one revealed is 0 (if yes, all the around tiles are revealed)
            else {
                this->_score++;
                this->iterAround(tileCoords->first, tileCoords->second,
                    std::function<void(size_t, size_t)>(
                        [this, &revealTiles](size_t x, size_t y) -> void
                        {
                            if (!this->getTile(x, y).isRevealed() && this->getTile(x, y).getId() == Tile::N0)
                                this->iterAround(x, y, revealTiles);
                        }
                    )
                );
            }
        }
    }
}

void arcade::Minesweeper::flag(std::pair<int, int> mousePos)
{
    std::optional<std::pair<size_t, size_t>> tileCoords = this->getTilePosFromMouseClick(mousePos);

    if (tileCoords != std::nullopt && !this->getTile(tileCoords->first, tileCoords->second).isRevealed()) {
        if (this->getTile(tileCoords->first, tileCoords->second).isFlaged()) {
            this->getTile(tileCoords->first, tileCoords->second).flag(false);
            this->_bombsLeft++;
        } else {
            this->getTile(tileCoords->first, tileCoords->second).flag(true);
            if (this->_bombsLeft > 0)
                this->_bombsLeft--;
        }
        this->refreshMapData(tileCoords->first, tileCoords->second);
    }
}

bool arcade::Minesweeper::areCoordsInRange(size_t x, size_t y)
{
    return !(y >= this->_map.size() || x >= this->_map[y].size());
}

void arcade::Minesweeper::iterAround(size_t x, size_t y, std::function<void(size_t, size_t)> callback)
{
    long longX = static_cast<long>(x);
    long longY = static_cast<long>(y);

    // explore all the tiles around a certain one and call a function on all of the tiles (except the middle one)
    if (!this->areCoordsInRange(x, y))
        throw std::out_of_range("Tile coords out of range");
    for (long i = longY - 1; i <= longY + 1; i++) {
        for (long j = longX - 1; j <= longX + 1; j++) {
            // check if coords are in the map range
            if (i < 0 || static_cast<size_t>(i) >= this->_map.size() || j < 0 || static_cast<size_t>(j) >= this->_map[i].size())
                continue;
            // check if the tile is the middle one (the current)
            if (i == longY && j == longX)
                continue;
            callback(static_cast<size_t>(j), static_cast<size_t>(i));
        }
    }
}

void arcade::Minesweeper::firstMoveManager(size_t x, size_t y)
{
    if (!this->_firstMove)
        return;
    // recreate the map until the clicked tile is a void one
    while (this->getTile(x, y).getId() != Tile::N0)
        this->initMap();
    this->_firstMove = false;
}

bool arcade::Minesweeper::isGameWon()
{
    for (size_t i = 0; i < this->_map.size(); i++)
        for (size_t j = 0; j < this->_map[i].size(); j++) {
            if (!this->getTile(j, i).isRevealed() && this->getTile(j, i).getId() != Tile::BOMB)
                return false;
            if (!this->getTile(j, i).isFlaged() && this->getTile(j, i).getId() == Tile::BOMB)
                return false;
        }
    return true;
}

void arcade::Minesweeper::revealMines()
{
    for (size_t i = 0; i < this->_map.size(); i++)
        for (size_t j = 0; j < this->_map[i].size(); j++)
            if (this->getTile(j, i).getId() == Tile::BOMB && !this->getTile(j, i).isRevealed()) {
                this->getTile(j, i).reveal();
                this->refreshMapData(j, i);
            }
}

void arcade::Minesweeper::inputManager(Event &evt)
{
    if (evt.getType() == Event::Type::R) {
        this->setGame();
    } else if (this->_status == PLAYING && evt.isMouseEvent()) {
        if (evt.getType() == Event::Type::MOUSE_LEFT_CLICK)
            this->mine(evt.getMousePosition());
        else if (evt.getType() == Event::Type::MOUSE_RIGHT_CLICK)
            this->flag(evt.getMousePosition());
    }
}

void arcade::Minesweeper::setTexts(int64_t elapsedTime)
{
    this->_data.getTexts().clear();
    this->_data.getTexts().push_back(Text("TIME : " + std::to_string(TIME_LIMIT_SECONDS - elapsedTime), 0, 30, 30));
    this->_data.getTexts().push_back(Text("BOMBS : " + std::to_string(this->_bombsLeft), 0, 0, 30));
    this->_data.getTexts().push_back(Text("SCORE : " + std::to_string(this->_score), 0, 60, 30));
    if (this->_status == WIN)
        this->_data.getTexts().push_back(Text("You won !", 0, WINDOW_HEIGHT / 2, 200));
    else if (this->_status == LOSE)
        this->_data.getTexts().push_back(Text("You lost !", 0, WINDOW_HEIGHT / 2, 200));
}

void arcade::Minesweeper::compute(std::queue<Event> &eventQueue)
{
    int64_t elapsedTime = std::chrono::duration_cast<std::chrono::seconds>
        (std::chrono::high_resolution_clock::now() - this->_timer).count();

    // manage time limit
    if (elapsedTime >= TIME_LIMIT_SECONDS) {
        this->_status = LOSE;
        elapsedTime = TIME_LIMIT_SECONDS;
    }
    // manage inputs caught by the graphical lib
    while (!eventQueue.empty()) {
        this->inputManager(eventQueue.front());
        if (this->_status == PLAYING && eventQueue.front().isMouseEvent() && this->isGameWon()) {
            this->_status = WIN;
            this->_score += TIME_LIMIT_SECONDS - elapsedTime;
        }
        eventQueue.pop();
    }
    // set the game texts
    this->setTexts(elapsedTime);
}

std::unique_ptr<arcade::metadata::metadata_t> &arcade::Minesweeper::getMetadata()
{
    return this->_metadata;
}

arcade::Minesweeper::Tile &arcade::Minesweeper::getTile(size_t x, size_t y)
{
    if (!this->areCoordsInRange(x, y))
        throw std::out_of_range("Tile coords out of range");
    return this->_map[y][x];
}

void arcade::Minesweeper::mapDisplay()
{
    for (size_t i = 0; i < this->_map.size(); i++) {
        for (size_t j = 0; j < this->_map[i].size(); j++) {
            std::cout << this->getTile(j, i).getId() << " ";
        }
        std::cout << std::endl;
    }
}

std::optional<std::pair<size_t, size_t>> arcade::Minesweeper::getTilePosFromMouseClick(const std::pair<int, int> &mousePos)
{
    int x1 = (WINDOW_WIDTH - this->_metadata->matrixWidth * CHUNK_SIZE) / 2;
    int y1 = (WINDOW_HEIGHT - this->_metadata->matrixHeight * CHUNK_SIZE) / 2;
    int x2 = WINDOW_WIDTH - x1;
    int y2 = WINDOW_HEIGHT - y1;
    int x;
    int y;

    // check if the mouse click isn't outside the window range
    if (!(mousePos.first >= 0 && mousePos.first <= WINDOW_WIDTH && mousePos.second >= 0 && mousePos.second <= WINDOW_HEIGHT))
        return std::nullopt;
    // check if the mouse click is somewhere on the grid
    if (!(mousePos.first >= x1 && mousePos.first <= x2 && mousePos.second >= y1 && mousePos.second <= y2))
        return std::nullopt;
    x = (mousePos.first - x1) / CHUNK_SIZE;
    y = (mousePos.second - y1) / CHUNK_SIZE;
    // check if the output tile coords is in range
    if (x < 0 || x >= static_cast<int>(this->_metadata->matrixWidth) || y < 0 || y >= static_cast<int>(this->_metadata->matrixHeight))
        return std::nullopt;
    return std::pair<size_t, size_t>(static_cast<size_t>(x), static_cast<size_t>(y));
}

extern "C"
{
    arcade::metadata::metadata_t *getLibMetadata()
    {
        arcade::Minesweeper tmp;

        return new arcade::metadata::metadata_t(*tmp.getMetadata());
    }

    arcade::IGame *getLibEntryPoint()
    {
        return new arcade::Minesweeper;
    }
}
