/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#include "games/menu/Menu.hpp"

const std::unordered_map<arcade::Event::Type, char> arcade::Menu::_eventCharMap = {
    {arcade::Event::Type::A, 'a'},
    {arcade::Event::Type::B, 'b'},
    {arcade::Event::Type::C, 'c'},
    {arcade::Event::Type::D, 'd'},
    {arcade::Event::Type::E, 'e'},
    {arcade::Event::Type::F, 'f'},
    {arcade::Event::Type::G, 'g'},
    {arcade::Event::Type::H, 'h'},
    {arcade::Event::Type::I, 'i'},
    {arcade::Event::Type::J, 'j'},
    {arcade::Event::Type::K, 'k'},
    {arcade::Event::Type::L, 'l'},
    {arcade::Event::Type::M, 'm'},
    {arcade::Event::Type::N, 'n'},
    {arcade::Event::Type::O, 'o'},
    {arcade::Event::Type::P, 'p'},
    {arcade::Event::Type::Q, 'q'},
    {arcade::Event::Type::R, 'r'},
    {arcade::Event::Type::S, 's'},
    {arcade::Event::Type::T, 't'},
    {arcade::Event::Type::U, 'u'},
    {arcade::Event::Type::V, 'v'},
    {arcade::Event::Type::W, 'w'},
    {arcade::Event::Type::X, 'x'},
    {arcade::Event::Type::Y, 'y'},
    {arcade::Event::Type::Z, 'z'}
};

arcade::Menu::Menu():
    _selectedGraphic(0),
    _selectedGame(0),
    _playerName(""),
    _gameLibs(),
    _graphicLibs()
{
    this->init_mapReferences(this->getData());
}

void arcade::Menu::init_mapReferences(arcade::Data &data)
{
    this->addReference(AM::Chunk::EMPTY, "empty.png", '-', data);
}

void arcade::Menu::addReference(int label, std::string path, char symbol, Data &data)
{
    data.getMapReferences().emplace(label, std::pair<std::string, char>(std::string(ASSETS_PATH) + path, symbol));
}

void arcade::Menu::setLibsNames()
{
    std::vector<Text> &txt = this->getData().getTexts();

    if (txt.empty()) {
        return;
    }
    txt.pop_back();
    while (txt.back().getContent() != ":") {
        this->_graphicLibs.push_back(txt.back().getContent());
        txt.pop_back();
    }
    txt.pop_back();
    while (!txt.empty()) {
        this->_gameLibs.push_back(txt.back().getContent());
        txt.pop_back();
    }
}

void arcade::Menu::compute(std::queue<arcade::Event> &eventQueue)
{
    this->handleTexts();
    this->handleEvents(eventQueue);
}

void arcade::Menu::handleTexts()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();

    if (!texts.empty() && texts.back().getContent() == "$-libs")
        this->setLibsNames();
    texts.clear();
    texts.emplace_back(std::string("ARCADE"), 100, 200, 75);
    texts.emplace_back(std::string(""), 0, 0, 0);
    texts.emplace_back(std::string("Game:"), 100, 300, 35);
    if (!this->_gameLibs.empty())
        texts.emplace_back(this->_gameLibs[this->_selectedGame], 100, 340, 30);
    texts.emplace_back(std::string(""), 0, 0, 0);
    texts.emplace_back(std::string("Graphic lib:"), 100, 400, 35);
    if (!this->_graphicLibs.empty())
        texts.emplace_back(this->_graphicLibs[this->_selectedGraphic], 100, 440, 30);
    texts.emplace_back(std::string(""), 0, 0, 0);
    texts.emplace_back(std::string("Playername:"), 100, 500, 35);
    texts.emplace_back(std::string(this->_playerName), 100, 540, 30);
    texts.emplace_back(std::string(""), 0, 0, 0);
    this->handleLeadeboard();
    texts.emplace_back(std::string(""), 0, 0, 0);
    texts.emplace_back(std::string("( graphical <> | game ^v | playername a->z | start ENTER )"), 100, 800, 20);
}

void arcade::Menu::handleLeadeboard()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();
    ScoreManager sm;
    std::optional<std::vector<std::pair<std::string, long>>> scores;
    int index = 0;

    texts.emplace_back("LEADERBOARD", 650, 250, 35);
    scores = sm.getScoresFromGame(this->_gameLibs[this->_selectedGame]);
    if (scores.has_value()) {
        for (std::pair<std::string, long> score : scores.value()) {
            texts.emplace_back(score.first + " : " + std::to_string(score.second), 650, 300 + (35 * index), 30);
            index++;
        }
    } else {
        texts.emplace_back("no scores", 650, 300, 30);
    }
}

void arcade::Menu::handleEvents(std::queue<arcade::Event> &eventQueue)
{
    while (!eventQueue.empty()) {
        this->eventSwitch(eventQueue.front());
        eventQueue.pop();
    }
}

void arcade::Menu::eventSwitch(Event &event)
{
    switch (event.getType())
    {
        case arcade::Event::Type::UP:
            if (this->_gameLibs.size() == this->_selectedGame + 1)
                this->_selectedGame = 0;
            else
                this->_selectedGame++;
            break;
        case arcade::Event::Type::DOWN:
            if (this->_selectedGame == 0)
                this->_selectedGame = this->_gameLibs.size() - 1;
            else
                this->_selectedGame--;
            break;
        case arcade::Event::Type::RIGHT:
            if (this->_graphicLibs.size() == this->_selectedGraphic + 1)
                this->_selectedGraphic = 0;
            else
                this->_selectedGraphic++;
            break;
        case arcade::Event::Type::LEFT:
            if (this->_selectedGraphic == 0)
                this->_selectedGraphic = this->_graphicLibs.size() - 1;
            else
                this->_selectedGraphic--;
            break;
        case arcade::Event::Type::ENTER:
            this->runGame();
            break;
        default:
            this->handlePlayerName(event);
            break;
    }
}

void arcade::Menu::handlePlayerName(arcade::Event &event)
{
    if (event.getType() == arcade::Event::Type::DEL && !this->_playerName.empty())
        this->_playerName.pop_back();
    else if (this->_playerName.size() < MAX_PLAYER_NAME_LENGTH && this->_eventCharMap.find(event.getType()) != this->_eventCharMap.end())
        this->_playerName.push_back(this->_eventCharMap.at(event.getType()));
}


void arcade::Menu::runGame()
{
    this->getData().getTexts().emplace_back("$-swgme:" + this->_gameLibs[this->_selectedGame], -400, -400, 0);
    this->getData().getTexts().emplace_back("$-swgrc:" + this->_graphicLibs[this->_selectedGraphic], -400, -400, 0);
    this->getData().getTexts().emplace_back("$-swply:" + this->_playerName, -400, -400, 0);
}

extern "C"
{
    bool *isGame()
    {
        return new bool(true);
    }

    arcade::IGame *getLibEntryPoint()
    {
        return new arcade::Menu;
    }
}
