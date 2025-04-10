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

bool arcade::AGame::setHighScore(const std::string &gameName, const std::string &username, long score)
{
    ScoreManager sm;
    std::optional<std::pair<std::string, long>> bestScore;

    sm.setNewScore(gameName, username, score);
    bestScore = sm.getBestScore(gameName);
    if (bestScore == std::nullopt)
        return false;
    return bestScore->first == username && bestScore->second == score;
}
