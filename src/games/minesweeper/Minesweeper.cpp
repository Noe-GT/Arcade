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
    _hiddenFilepath("assets/games/minesweeper/hidden")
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
        case N9:
            this->_filepath = "assets/games/minesweeper/case9";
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
    _firstMove(true)
{
    this->setMetadatas();
    this->initMap();
}

void arcade::Minesweeper::setMetadatas()
{
    this->_metadatas = std::make_unique<metadata::metadata_t>();
    this->_metadatas->libName = "arcade_minesweeper.so";
    this->_metadatas->name = "MineSweeper";
    this->_metadatas->type = arcade::metadata::GAME;
    this->_metadatas->matrixX = 20;
    this->_metadatas->matrixY = 15;
}

void arcade::Minesweeper::initMap()
{
}

void arcade::Minesweeper::compute(std::vector<Event> &eventQueue)
{
    (void)eventQueue;
}

std::unique_ptr<arcade::metadata::metadata_t> &arcade::Minesweeper::getMetadatas()
{
    return this->_metadatas;
}

extern "C"
{
    arcade::metadata::metadata_t *getMetadatas()
    {
        arcade::Minesweeper obj;

        return obj.getMetadatas().get();
    }

    arcade::IGame *arcadeEntryPoint()
    {
        return new arcade::Minesweeper;
    }
}
