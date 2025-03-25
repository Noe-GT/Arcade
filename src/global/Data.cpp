/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#include "global/Data.hpp"

Data::Data()
{
}

std::vector<std::vector<int>> &Data::getGameMap()
{
    return this->_gameMap;
}

std::map<int, std::pair<std::string, char>> &Data::getMapReferences()
{
    return this->_mapReferences;
}

std::queue<Event> &Data::getEventsQueue()
{
    return this->_eventsQueue;
}

Event Data::popEvent()
{
    Event tmp = this->_eventsQueue.front();

    this->_eventsQueue.pop();
    return tmp;
}

void Data::pushEvent(Event event)
{
    this->_eventsQueue.push(event);
}

std::pair<std::string, char> &Data::getReference(int label)
{
    return this->_mapReferences[label];
}
