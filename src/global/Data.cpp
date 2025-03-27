/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#include "global/Data.hpp"

arcade::Text::Text(std::string content, int x, int y, int size):
    _content(content),
    _pos(x, y),
    _size(size)
{
}

std::string arcade::Text::getContent() const
{
    return this->_content;
}

std::pair<int, int> arcade::Text::getPosition() const
{
    return this->_pos;
}

int arcade::Text::getSize() const
{
    return this->_size;
}

arcade::Data::Data()
{
}

std::vector<std::vector<int>> arcade::Data::getGameMap() const
{
    return this->_gameMap;
}

std::map<int, std::pair<std::string, char>> arcade::Data::getMapReferences() const
{
    return this->_mapReferences;
}

std::pair<std::string, char> arcade::Data::getReference(int label) const
{
    return this->_mapReferences.at(label);
}

std::vector<arcade::Text> arcade::Data::getTexts() const
{
    return this->_texts;
}
