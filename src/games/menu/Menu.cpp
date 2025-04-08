/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#include "games/menu/Menu.hpp"

arcade::Menu::Menu() :
_selectedGraphic(0),
_selectedGame(0),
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

    if (texts.back().getContent() == "$-libs")
        this->setLibsNames();
    texts.clear();
    texts.emplace_back(std::string("ARCADE"), 450, 250, 50);
    texts.emplace_back(std::string("Game:"), 400, 400, 20);
    texts.emplace_back(this->_gameLibs[this->_selectedGame], 400, 450, 20);
    texts.emplace_back(std::string("Graphic lib:"), 700, 400, 20);
    texts.emplace_back(this->_graphicLibs[this->_selectedGraphic], 700, 450, 20);
}

bool arcade::Menu::handleEvents(std::queue<arcade::Event> &eventQueue)
{
    while (!eventQueue.empty()) {
        if (this->eventLibSwitch(eventQueue.front())) {
            eventQueue.pop();
            return true;
        }
        this->eventSwitch(eventQueue.front());
        eventQueue.pop();
    }
    return false;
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
        // case arcade::Event::Type::MOUSE_LEFT_CLICK:
        //     this->getData().getGameMap()[0][0] = event.getMousePosition().first;
        //     this->getData().getGameMap()[0][1] = event.getMousePosition().second;
        //     break;
        //     case arcade::Event::Type::MOUSE_RIGHT_CLICK:
        //     this->getData().getGameMap()[0][] = event.getMousePosition().first;
        //     this->getData().getGameMap()[0][1] = event.getMousePosition().second;
        //     break;
        default:
            break;
    }
}

bool arcade::Menu::eventLibSwitch(Event &event)
{
    if (event.getType() == arcade::Event::Type::L) {
        this->getData().getTexts().emplace_back("$-swgrc:$next", 0, 0, 0);
        return true;
    }
    if (event.getType() == arcade::Event::Type::M) {
        this->getData().getTexts().emplace_back("$-swgme:$next", 0, 0, 0);
        return true;
    }
    return false;
}

void arcade::Menu::runGame()
{
    this->getData().getTexts().emplace_back("$-swgme:" + this->_gameLibs[this->_selectedGame], -400, -400, 0);
    this->getData().getTexts().emplace_back("$-swgrc:" + this->_graphicLibs[this->_selectedGraphic], -400, -400, 0);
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
