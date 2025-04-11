/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** ScoreManager
*/

#ifndef SCOREMANAGER_HPP_
#define SCOREMANAGER_HPP_

#define SCOREBOARD_FILENAME ".scoreboard"
#define MAX_STORABLE_SCORES 5

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <utility>
#include <algorithm>
#include <optional>
#include "global/Exceptions.hpp"

class ScoreManager
{
    public:
        ScoreManager();
        ~ScoreManager() = default;
        std::optional<const std::pair<std::string, long>> getBestScore(const std::string &gameName) const;
        std::optional<const std::vector<std::pair<std::string, long>>> getScoresFromGame(const std::string &gameName) const;
        void setNewScore(const std::string &gameName, const std::string &playerName, long score);
        void display() const;

    private:
        void resetScoreboardFile();
        void delExtraScores();
        void sortScoreboard();
        bool isExistingPlayer(const std::string &gameName, const std::string &playerName) const;
        void retrScoreboard();
        bool isNumber(const std::string &str) const;
        size_t getIStringStreamLength(const std::string &str) const;
        std::unordered_map<std::string, std::vector<std::pair<std::string, long>>> _scoreboard;
};

#endif /* !SCOREMANAGER_HPP_ */
