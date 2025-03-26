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

arcade::Event arcade::Data::popEvent()
{
    Event tmp = this->_eventsQueue.front();

    this->_eventsQueue.pop();
    return tmp;
}

void arcade::Data::pushEvent(Event event)
{
    this->_eventsQueue.push(event);
}

std::pair<std::string, char> &arcade::Data::getReference(int label)
{
    return this->_mapReferences[label];
}
