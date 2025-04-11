/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** ScoreManager
*/

#include "global/ScoreManager.hpp"

ScoreManager::ScoreManager()
{
    this->retrScoreboard();
}

void ScoreManager::display() const
{
    for (const std::pair<const std::string, std::vector<std::pair<std::string, long>>> &it : this->_scoreboard) {
        std::cout << it.first << " :" << std::endl;
        for (size_t i = 0; i < it.second.size(); i++) {
            std::cout << "\t" << it.second[i].first << " (" << it.second[i].second << ")" << std::endl;
        }
    }
}

bool ScoreManager::isExistingPlayer(const std::string &gameName, const std::string &playerName) const
{
    if (this->_scoreboard.find(gameName) == this->_scoreboard.end())
        return false;
    const std::vector<std::pair<std::string, long>> &list = this->_scoreboard.at(gameName);
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].first == playerName)
            return true;
    return false;
}

void ScoreManager::retrScoreboard()
{
    std::fstream file(SCOREBOARD_FILENAME, std::fstream::in);
    std::string line;
    std::istringstream iss;
    std::string gameName;
    std::string playerName;
    std::string scoreStr;
    long score;

    if (!file.is_open()) {
        file.open(SCOREBOARD_FILENAME, std::fstream::out);
        file.close();
        return;
    }
    if (!file.is_open() || file.bad() || file.fail())
        throw ScoreboardException("Can't open file");
    while (std::getline(file, line)) {
        if (this->getIStringStreamLength(line) != 3) {
            file.close();
            throw ScoreboardException("Scoreboard badly formated");
        }
        iss.str(line);
        iss >> gameName >> playerName >> scoreStr;
        if (!this->isNumber(scoreStr)) {
            file.close();
            throw ScoreboardException("Third element in scoreboard must be a number");
        }
        score = std::stol(scoreStr);
        if (!this->isExistingPlayer(gameName, playerName))
            this->_scoreboard[gameName].emplace_back(playerName, score);
        iss.clear();
    }
    file.close();
    this->sortScoreboard();
    this->delExtraScores();
}

void ScoreManager::delExtraScores()
{
    for (std::pair<const std::string, std::vector<std::pair<std::string, long>>> &it : this->_scoreboard)
        while (it.second.size() > MAX_STORABLE_SCORES)
            it.second.pop_back();
}

void ScoreManager::sortScoreboard()
{
    for (std::pair<const std::string, std::vector<std::pair<std::string, long>>> &it : this->_scoreboard) {
        std::sort(it.second.begin(), it.second.end(),
            [](const std::pair<std::string, long> &a, const std::pair<std::string, long> &b)
            {
                return a.second > b.second;
            }
        );
    }
}

std::optional<const std::pair<std::string, long>> ScoreManager::getBestScore(const std::string &gameName) const
{
    if (this->_scoreboard.find(gameName) == this->_scoreboard.end())
        return std::nullopt;
    const std::vector<std::pair<std::string, long>> &list = this->_scoreboard.at(gameName);
    if (list.empty())
        return std::nullopt;
    return list[0];
}

std::optional<const std::vector<std::pair<std::string, long>>> ScoreManager::getScoresFromGame(const std::string &gameName) const
{
    if (this->_scoreboard.find(gameName) == this->_scoreboard.end())
        return std::nullopt;
    return this->_scoreboard.at(gameName);
}

void ScoreManager::setNewScore(const std::string &gameName, const std::string &playerName, long score)
{
    size_t i = 0;

    // immediatly add new score if game doesnt exist
    if (this->_scoreboard.find(gameName) == this->_scoreboard.end()) {
        this->_scoreboard[gameName].emplace_back(playerName, score);
        return this->resetScoreboardFile();
    }
    std::vector<std::pair<std::string, long>> &list = this->_scoreboard.at(gameName);
    for (; i < list.size(); i++) {
        // if the player has already a better score, nothing is changed
        if (list[i].first == playerName && list[i].second >= score) {
            break;
        } else if (list[i].second < score) { // if the new score beats the current one, it is inserted before
            list.insert(list.begin() + i, std::pair(playerName, score));
            break;
        }
    }
    // if the score hasnt been inserted or found, it is added to the end
    if (i == list.size()) {
        list.push_back(std::pair(playerName, score));
    }
    // the list of score for a game is explored and all scores previously done by the player are deleted
    for (size_t j = 0; j < list.size(); j++) {
        if (j == i) {
            continue;
        } else if (list[j].first == playerName) {
            list.erase(list.begin() + j);
        }
    }
    // the list is resized to only contain MAX_STORABLE_SCORES scores
    while (list.size() > MAX_STORABLE_SCORES) {
        list.pop_back();
    }
    // the new file is written
    this->resetScoreboardFile();
}

void ScoreManager::resetScoreboardFile()
{
    std::fstream file(".arcade_tmp", std::fstream::out);

    if (!file.is_open() || file.bad() || file.fail())
        throw ScoreboardException("Can't open file");
    for (std::pair<const std::string, std::vector<std::pair<std::string, long>>> it : this->_scoreboard) {
        const std::vector<std::pair<std::string, long>> &list = it.second;
        for (size_t i = 0; i < list.size(); i++) {
            file << it.first << " " << list[i].first << " " << list[i].second << std::endl;
        }
    }
    file.close();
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

size_t ScoreManager::getIStringStreamLength(const std::string &str) const
{
    size_t len = 0;
    std::string tmp;
    std::istringstream iss(str);

    while (iss >> tmp)
        len++;
    return len;
}
