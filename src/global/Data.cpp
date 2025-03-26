/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#include "global/Data.hpp"

arcade::Data::Data()
{
}

std::vector<std::vector<int>> &arcade::Data::getGameMap()
{
    return this->_gameMap;
}

std::map<int, std::pair<std::string, char>> &arcade::Data::getMapReferences()
{
    return this->_mapReferences;
}

std::queue<arcade::Event> &arcade::Data::getEventsQueue()
{
    return this->_eventsQueue;
}

std::pair<std::string, char> &arcade::Data::getReference(int label)
{
    return this->_mapReferences[label];
}
