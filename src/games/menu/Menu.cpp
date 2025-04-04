/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#include "games/menu/Menu.hpp"

arcade::Menu::Menu() :
// _libLister(),
_selectedGraphic(0),
_selectedGame(0)
{
    this->getData().getGameMap() = std::vector(MAPY, std::vector(MAPX, 0));
    this->init_mapReferences(this->getData());
    this->handleTexts();
}

void arcade::Menu::init_mapReferences(arcade::Data &data)
{
    this->addReference(AM::Chunk::EMPTY, "empty.png", '-', data);
}

void arcade::Menu::addReference(int label, std::string path, char symbol, Data &data)
{
    data.getMapReferences().emplace(label, std::pair<std::string, char>(std::string(ASSETS_PATH) + path, symbol));
}

void arcade::Menu::compute(std::queue<arcade::Event> &eventQueue)
{
    this->handleTexts();
    this->handleEvents(eventQueue);
}

void arcade::Menu::handleTexts()
{
    std::vector<arcade::Text> &texts = this->getData().getTexts();

    texts.clear();
    texts.emplace_back(std::string("ARCADE"), 450, 250, 50);
    texts.emplace_back(std::string("Game:"), 400, 400, 20);
    // texts.emplace_back(this->_libLister.getGameLibs()[this->_selectedGame], 400, 450, 20);
    texts.emplace_back(std::string("Graphic lib:"), 700, 400, 20);
    // texts.emplace_back(this->_libLister.getGraphicalLibs()[this->_selectedGraphic], 700, 450, 20);
}

void arcade::Menu::handleEvents(std::queue<arcade::Event> &eventQueue)
{
    (void)eventQueue;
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
