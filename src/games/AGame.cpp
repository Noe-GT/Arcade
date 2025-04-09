/*
** EPITECH PROJECT, 2025
** arcade*
** File description:
** AGame
*/

#include "games/AGame.hpp"

arcade::AGame::AGame():
    _highScore(UNDEFINED)
{
}

arcade::Data &arcade::AGame::getData()
{
    return this->_data;
}

bool arcade::AGame::setHighScore(const std::string &gameName, long score)
{
    ScoreManager sm;

    try {
        if (sm.get(gameName) < score) {
            sm.set(gameName, score);
            return true;
        }
        return false;
    } catch(const std::out_of_range &e) {
        sm.set(gameName, score);
        return true;
    }
}
