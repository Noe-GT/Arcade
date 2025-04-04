/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** ScoreManager
*/

#ifndef SCOREMANAGER_HPP_
#define SCOREMANAGER_HPP_

#define SCOREBOARD_FILENAME ".scoreboard"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "global/Exceptions.hpp"

class ScoreManager
{
    public:
        ScoreManager();
        ~ScoreManager() = default;
        long get(const std::string &gameName) const;
        void set(const std::string &gameName, long score);

    private:
        bool isNumber(const std::string &str) const;
        size_t getStringStreamLength(std::stringstream &&ss) const;
        bool isScoreboardSane() const;
};

#endif /* !SCOREMANAGER_HPP_ */
