/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "core/Core.hpp"

arcade::Core::Core(const std::string &graphicalLib) :
_libLister()
{
    this->_libLister.display();
    if (!this->_libLister.isGraphicalLib(graphicalLib))
        throw LibraryLoadingException("bad graph lib");
    if (!this->_libLister.isGameLib(MENU_LIB))
        throw LibraryLoadingException("bad game lib");

    this->_graphLoader = std::make_unique<DLLoader>(graphicalLib);
    this->_graphical.reset(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
    this->_gameLoader = std::make_unique<DLLoader>(this->_libLister.getLibDirectory() + MENU_LIB);
    this->_game.reset(this->_gameLoader->getInstance<IGame>("getLibEntryPoint"));

    this->_loadedGame = this->_libLister.getIndexGame(MENU_LIB);
    this->_loadeGraphical = this->_libLister.getIndexGraphical(graphicalLib);
    this->menuHandler();
}

std::unique_ptr<arcade::IGame> &arcade::Core::getGame()
{
    return this->_game;
}

std::unique_ptr<arcade::IGraphical> &arcade::Core::getGraphical()
{
    return this->_graphical;
}

std::queue<arcade::Event> &arcade::Core::getEventQueue()
{
    return this->_eventQueue;
}

void arcade::Core::run()
{
    std::queue<arcade::Event> events = this->getEventQueue();

    while (1) {
        this->_graphical->display(this->_game->getData());
        this->_game->compute(events);
        this->handleLibSwitch();
        this->_graphical->catchEvent(events);
        if (!events.empty() && events.front().getType() == arcade::Event::Type::WINDOW_CLOSED)
            return;
    }
}

void arcade::Core::handleEvents()
{
    size_t len = this->_eventQueue.size();

    for (size_t i = 0; i < len; i++) {
        this->_eventQueue.push(this->_eventQueue.front());
        this->_eventQueue.pop();
    }
}

void arcade::Core::libSwitchNext(arcade::Core::Libtype type)
{
    if (type == arcade::Core::Libtype::GRAPHIC) {
        this->_loadeGraphical++;
        if (this->_loadeGraphical >= this->_libLister.getGraphicalLibs().size())
            this->_loadeGraphical = 0;
        // std::cout << "lib: " << this->_libLister.getGraphicalLibs()[this->_loadeGraphical] << std::endl;
        // this->_graphical.reset();
        // this->_graphLoader.reset();
        // std::cout << "reset" << std::endl;
        // this->_graphLoader = std::make_unique<DLLoader>(this->_libLister.getLibDirectory() + this->_libLister.getGraphicalLibs()[this->_loadeGraphical]);
        // std::cout << "loaded nxt" << std::endl;
        // // this->_graphical.reset();
        // this->_graphical = std::unique_ptr<IGraphical>(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
    }
}

void arcade::Core::handleLibSwitch()
{
    std::string temp = this->_game->getData().getTexts().back().getContent();
    size_t delPos = temp.find(":");
    std::string key;
    std::string value;

    if (delPos != std::string::npos) {
        key = temp.substr(0, delPos);
        value = temp.substr(delPos + 1, temp.length());

        if (key == "$-swgrc") {
            std::cout << "switch graphical" << std::endl;
            if (value == "$next")
                this->libSwitchNext(arcade::Core::Libtype::GRAPHIC);
            else {
                this->_graphLoader.reset(new DLLoader (this->_libLister.getLibDirectory() + value));
                std::cout << "loaded" << std::endl;
                this->_graphical.reset();
                this->_graphical = std::unique_ptr<IGraphical>(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
            }
            this->_game->getData().getTexts().pop_back();
        } else if (key == "$-swgme") {
            if (value == "$next")
                this->libSwitchNext(arcade::Core::Libtype::GAME);
            else {
                this->_gameLoader.reset(new DLLoader (this->_libLister.getLibDirectory() + value));
                this->_game.reset();
                this->_game = std::unique_ptr<IGame>(this->_gameLoader->getInstance<IGame>("getLibEntryPoint"));
            }
            this->_game->getData().getTexts().pop_back();
        }
    }
}

void arcade::Core::menuHandler()
{
    for (std::string libName : this->_libLister.getGameLibs()) {
        if (libName != MENU_LIB)
            this->_game->getData().getTexts().push_back(arcade::Text(libName, 0, 0, 0));
    }
    this->_game->getData().getTexts().push_back(arcade::Text(":", 0, 0, 0));
    for (std::string libName : this->_libLister.getGraphicalLibs())
        this->_game->getData().getTexts().push_back(arcade::Text(libName, 0, 0, 0));
    this->_game->getData().getTexts().push_back(arcade::Text("$-libs", 0, 0, 0));
}