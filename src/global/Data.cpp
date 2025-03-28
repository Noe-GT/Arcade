/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#include "global/Data.hpp"
#include <iostream>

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

void arcade::Data::setGameMap(std::vector<std::vector<int>> newMap)
{
    this->_gameMap = newMap;
}

void arcade::Data::setGameMapCell(int x, int y, int value)
{
    if (x >= (int)this->_gameMap.size())
        throw OutOfRangeException("x is out of range");
    if (y >= (int)this->_gameMap[x].size())
        throw OutOfRangeException("y is out of range");
    this->_gameMap[x][y] = value;
}

void arcade::Data::setMapReferences(std::map<int, std::pair<std::string, char>> newMapReferences)
{
    this->_mapReferences = newMapReferences;
}

void arcade::Data::setTexts(std::vector<Text> newTexts)
{
    this->_texts = newTexts;
}

void arcade::Data::addText(Text newText)
{
    this->_texts.push_back(newText);
}
