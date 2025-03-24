/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#ifndef DATA_HPP_
#define DATA_HPP_

#include <vector>
#include <map>
#include <utility>
#include <string>
#include <queue>
#include "global/Event.hpp"

class Data
{
    public:
        Data();
        ~Data() = default;
        std::vector<std::vector<int>> &getGameMap();
        std::map<int, std::pair<std::string, char>> &getMapReferences();
        std::queue<Event> &getEventsQueue();
        void pushEvent(Event event);
        Event popEvent();
    private:
        std::vector<std::vector<int>> _gameMap;
        std::map<int, std::pair<std::string, char>> _mapReferences;
        std::queue<Event> _eventsQueue;
};

#endif /* !DATA_HPP_ */
