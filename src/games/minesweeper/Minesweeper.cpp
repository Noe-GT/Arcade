/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include "games/minesweeper/Minesweeper.hpp"

arcade::Minesweeper::Tile::Tile(TileId id):
    _id(id),
    _hiddenFilepath("assets/games/minesweeper/hidden"),
    _revealed(false)
{
    this->setFilepath();
}

void arcade::Minesweeper::Tile::setFilepath()
{
    switch (this->_id) {
        case N0:
            this->_filepath = "assets/games/minesweeper/empty";
            break;
        case N1:
            this->_filepath = "assets/games/minesweeper/case1";
            break;
        case N2:
            this->_filepath = "assets/games/minesweeper/case2";
            break;
        case N3:
            this->_filepath = "assets/games/minesweeper/case3";
            break;
        case N4:
            this->_filepath = "assets/games/minesweeper/case4";
            break;
        case N5:
            this->_filepath = "assets/games/minesweeper/case5";
            break;
        case N6:
            this->_filepath = "assets/games/minesweeper/case6";
            break;
        case N7:
            this->_filepath = "assets/games/minesweeper/case7";
            break;
        case N8:
            this->_filepath = "assets/games/minesweeper/case8";
            break;
        case BOMB:
            this->_filepath = "assets/games/minesweeper/bomb";
            break;
        default:
            throw LoadingException("Tile ID not found");
    }
}

arcade::Minesweeper::Tile::TileId arcade::Minesweeper::Tile::getId() const
{
    return this->_id;
}

std::string arcade::Minesweeper::Tile::getFilepath() const
{
    return this->_filepath;
}

std::string arcade::Minesweeper::Tile::getHiddenFilepath() const
{
    return this->_hiddenFilepath;
}

bool arcade::Minesweeper::Tile::isRevealed() const
{
    return this->_revealed;
}

void arcade::Minesweeper::Tile::resetId(TileId newId)
{
    this->_id = newId;
    this->setFilepath();
}

arcade::Minesweeper::Minesweeper():
    _status(PLAYING),
    _firstMove(true),
    _nbBombs(40),
    _bombsLeft(this->_nbBombs)
{
    this->setMetadata();
    this->initMap();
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

void arcade::Minesweeper::initMap()
{
    RandGen gen;
    size_t x;
    size_t y;

    this->_map.resize(this->_metadata->matrixHeight);
    for (size_t i = 0; i < this->_metadata->matrixHeight; i++)
        this->_map[i].resize(this->_metadata->matrixWidth, Tile(Tile::N0));
    for (size_t i = 0; i < this->_nbBombs; i++) {
        do {
            x = gen.get<size_t>(0, this->_metadata->matrixHeight - 1);
            y = gen.get<size_t>(0, this->_metadata->matrixWidth - 1);
        } while (this->getTile(x, y).getId() == Tile::BOMB);
        this->getTile(x, y).resetId(Tile::BOMB);
        this->incAroundTile(x, y);
    }
}

bool arcade::Minesweeper::areCoordsInRange(size_t x, size_t y)
{
    if (x >= this->_map.size())
        return false;
    if (y >= this->_map[x].size())
        return false;
    return true;
}

void arcade::Minesweeper::incAroundTile(size_t x, size_t y)
{
    if (!this->areCoordsInRange(x, y))
        throw std::out_of_range("Tile coords out of range");
    for (long i = static_cast<long>(x) - 1; i <= static_cast<long>(x) + 1; i++) {
        for (long j = static_cast<long>(y) - 1; j <= static_cast<long>(y) + 1; j++) {
            if (i < 0 || static_cast<size_t>(i) >= this->_map.size() || j < 0 || static_cast<size_t>(j) >= this->_map[i].size())
                continue;
            if (i == static_cast<long>(x) && j == static_cast<long>(y))
                continue;
            if (this->getTile(i, j).getId() == Tile::TileId::BOMB)
                continue;
            this->getTile(i, j).resetId(static_cast<Tile::TileId>(this->getTile(i, j).getId() + 1));
        }
    }
}

void arcade::Minesweeper::compute(std::queue<Event> &eventQueue)
{
    (void)eventQueue;
    this->mapDisplay();
}

std::unique_ptr<arcade::metadata::metadata_t> &arcade::Minesweeper::getMetadata()
{
    return this->_metadata;
}

arcade::Minesweeper::Tile &arcade::Minesweeper::getTile(size_t x, size_t y)
{
    if (!this->areCoordsInRange(x, y))
        throw std::out_of_range("Tile coords out of range");
    return this->_map[x][y];
}

size_t arcade::Minesweeper::getNbBombsAround(size_t x, size_t y)
{
    size_t n = 0;

    if (!this->areCoordsInRange(x, y))
        throw std::out_of_range("Tile coords out of range");
    for (size_t i = x - 1; i <= x + 1; i++) {
        for (size_t j = y - 1; j <= y + 1; j++) {
            try {
                if (this->getTile(i, j).getId() == Minesweeper::Tile::BOMB)
                    n++;
            } catch(const std::out_of_range &e) {
                continue;
            }
        }
    }
    return n;
}

void arcade::Minesweeper::mapDisplay() const
{
    for (size_t i = 0; i < this->_map.size(); i++) {
        for (size_t j = 0; j < this->_map[i].size(); j++) {
            std::cout << this->_map[i][j].getId() << " ";
        }
        std::cout << std::endl;
    }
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
