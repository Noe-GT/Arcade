/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** ScoreManager
*/

#include "global/ScoreManager.hpp"

ScoreManager::ScoreManager()
{
}

long ScoreManager::get(const std::string &gameName) const
{
    std::fstream file;
    std::string line;
    std::stringstream ss;
    std::string tmp;

    if (!this->isScoreboardSane())
        throw ScoreboardException("Scoreboard badly formated");
    file.open(SCOREBOARD_FILENAME, std::fstream::in);
    if (file.bad() || !file.is_open() || file.fail())
        throw ScoreboardException("Can't open file");
    while (std::getline(file, line)) {
        ss << line;
        ss >> tmp;
        if (tmp == gameName) {
            ss >> tmp;
            file.close();
            return std::stol(tmp);
        }
        ss.str("");
    }
    file.close();
    throw std::out_of_range("No game named '" + gameName + "' found in scoreboard");
}

void ScoreManager::set(const std::string &gameName, long score)
{
    std::fstream file;
    std::fstream res;
    std::string line;
    std::stringstream ss;
    std::string tmp;
    bool found = false;

    if (!this->isScoreboardSane())
        throw ScoreboardException("Scoreboard badly formated");
    file.open(SCOREBOARD_FILENAME, std::fstream::in);
    res.open(".arcade_tmp", std::fstream::out);
    if (file.bad() || !file.is_open() || file.fail() || res.bad() || !res.is_open() || res.fail())
        throw ScoreboardException("Can't open file");
    while (std::getline(file, line)) {
        ss << line;
        ss >> tmp;
        if (tmp == gameName) {
            found = true;
            res << tmp;
            res << " ";
            res << score;
            res << "\n";
        } else {
            res << line;
            res << "\n";
        }
        ss.str("");
    }
    file.close();
    if (!found) {
        res << gameName;
        res << " ";
        res << score;
        res << "\n";
    }
    res.close();
    std::remove(SCOREBOARD_FILENAME);
    std::rename(".arcade_tmp", SCOREBOARD_FILENAME);
}

bool ScoreManager::isNumber(const std::string &str) const
{
    for (size_t i = 0; i < str.size(); i++)
        if (std::isdigit(str[i]) == 0)
            return false;
    return true;
}

size_t ScoreManager::getStringStreamLength(std::stringstream &&ss) const
{
    size_t len = 0;
    std::string tmp;

    while (ss >> tmp)
        len++;
    return len;
}

bool ScoreManager::isScoreboardSane() const
{
    std::fstream file(SCOREBOARD_FILENAME, std::fstream::in);
    std::fstream newFile;
    std::string line;
    std::stringstream ss;
    std::string score;

    if (!file.is_open()) {
        newFile.open(SCOREBOARD_FILENAME, std::fstream::out);
        newFile.close();
        return true;
    }
    while (std::getline(file, line)) {
        if (this->getStringStreamLength(std::stringstream(line)) != 2) {
            file.close();
            return false;
        }
        ss << line;
        ss >> score;
        ss >> score;
        if (!this->isNumber(score)) {
            file.close();
            return false;
        }
        ss.str("");
    }
    file.close();
    return true;
}
