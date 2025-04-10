/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "core/Core.hpp"

arcade::Core::Core(const std::string &graphicalLib):
    _libLister(),
    _menuLib(this->_libLister.getIndexGame(MENU_LIB)),
    _userName("user")
{
    if (!this->_libLister.isGraphicalLib(graphicalLib))
        throw LibraryLoadingException("Invalid graphical library: " + graphicalLib);
    if (!this->_libLister.isGameLib(MENU_LIB))
        throw LibraryLoadingException("Invalid game library: " + std::string(MENU_LIB));

    this->_graphLoader = std::make_unique<DLLoader>(graphicalLib);
    this->_graphical.reset(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
    this->_gameLoader = std::make_unique<DLLoader>(this->_libLister.getLibDirectory() + MENU_LIB);
    this->_game.reset(this->_gameLoader->getInstance<IGame>("getLibEntryPoint"));

    this->_loadedGame = this->_menuLib;
    this->_loadedGraphical = this->_libLister.getIndexGraphical(graphicalLib);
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
    while (1) {
        this->_graphical->display(this->_game->getData());
        this->_game->compute(this->_eventQueue);
        this->handleCommands();
        this->_graphical->catchEvent(this->_eventQueue);
        if (!this->handleEvents())
            return;
    }
}

bool arcade::Core::handleEvents()
{
    size_t qSize = this->_eventQueue.size();
    for (size_t i = 0; i < qSize ; i++) {
        if (this->_eventQueue.front().getType() == arcade::Event::Type::WINDOW_CLOSED ||
            this->_eventQueue.front().getType() == arcade::Event::Type::ESCAPE)
            return false;
        if (this->_eventQueue.front().getType() == arcade::Event::Type::F1) {
            this->libSwitch(LGRAPH, libGetNext(LGRAPH));
        } else if (this->_eventQueue.front().getType() == arcade::Event::Type::F2 &&
            this->_loadedGame != this->_menuLib) {
            this->libSwitch(LGAME, libGetNext(LGAME));
        } else if (this->_eventQueue.front().getType() == arcade::Event::Type::TAB) {
            this->libSwitch(LGAME, this->_menuLib);
        } else
            this->_eventQueue.push(this->_eventQueue.front());
        this->_eventQueue.pop();
    }
    return true;
}

void arcade::Core::libSwitch(arcade::Core::Libtype type, size_t toLoad)
{
    if (type == LGRAPH && this->_loadedGraphical != toLoad) {
        this->_graphical.reset();
        this->_graphLoader = std::make_unique<DLLoader>(this->_libLister.getLibDirectory() + this->_libLister.getGraphicalLibs()[toLoad]);
        this->_graphical.reset(this->_graphLoader->getInstance<IGraphical>("getLibEntryPoint"));
        this->_loadedGraphical = toLoad;
    } else if (type == LGAME && this->_loadedGame != toLoad) {
        this->_game.reset();
        this->_gameLoader = std::make_unique<DLLoader>(this->_libLister.getLibDirectory() + this->_libLister.getGameLibs()[toLoad]);
        this->_game.reset(this->_gameLoader->getInstance<IGame>("getLibEntryPoint"));
        this->_loadedGame = toLoad;
        if (this->_loadedGame == this->_menuLib)
            this->menuHandler();
    }
}

void arcade::Core::handleLibSwitch(arcade::Core::Libtype libType, std::string &value)
{
    size_t libToLoad;

    if (libType == LGRAPH) {
        if (value == "$next")
            libToLoad = this->libGetNext(LGAME);
        else
            libToLoad = this->_libLister.getIndexGraphical(value);
        this->libSwitch(LGRAPH, libToLoad);
    } else if (libType == LGAME) {
        if (value == "$next")
            libToLoad = this->libGetNext(LGAME);
        else
            libToLoad = this->_libLister.getIndexGame(value);
        this->libSwitch(LGAME, libToLoad);
    }
}

void arcade::Core::handleCommands()
{
    std::string temp;
    size_t delPos;
    std::string command;
    std::string value;
    std::string gameName;
    long score;

    if (this->_game->getData().getTexts().empty())
        return;
    temp = this->_game->getData().getTexts().back().getContent();
    while (temp.size() > 2 && temp[0] == '$' && temp[1] == '-')
    {
        delPos = temp.find(":");
        if (delPos != std::string::npos) {
            command = temp.substr(0, delPos);
            value = temp.substr(delPos + 1, temp.length());
            if (command == "$-swgrc") {
                this->handleLibSwitch(LGRAPH, value);
            } else if (command == "$-swgme") {
                this->handleLibSwitch(LGAME, value);
            } else if (command == "$-gusrn") {
                if (value != "")
                    this->_userName = value;
            } else if (command == "$-score") {
                gameName = value.substr(0, value.find(';'));
                score = std::stol(value.substr(value.find(';') + 1));
                this->setHighScore(gameName, this->_userName, score);
            }
        }
        if (this->_game->getData().getTexts().empty())
            return;
        this->_game->getData().getTexts().pop_back();
        if (this->_game->getData().getTexts().empty())
            return;
        temp = this->_game->getData().getTexts().back().getContent();
    }
}

size_t arcade::Core::libGetNext(arcade::Core::Libtype type)
{
    size_t nextLib = 0;

    if (type == LGRAPH) {
        if (this->_loadedGraphical + 1 >= this->_libLister.getGraphicalLibs().size())
            nextLib = 0;
        else
            nextLib = this->_loadedGraphical + 1;
    } else if (type == LGAME) {
        if (this->_loadedGame + 1 >= this->_libLister.getGameLibs().size())
            nextLib = 0;
        else
            nextLib = this->_loadedGame + 1;
        if (nextLib == static_cast<size_t>(this->_menuLib)) {
            this->_loadedGame = nextLib;
            return this->libGetNext(LGAME);
        }
    }
    return nextLib;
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

bool arcade::Core::setHighScore(const std::string &gameName, const std::string &username, long score)
{
    ScoreManager sm;
    std::optional<std::pair<std::string, long>> bestScore;

    sm.setNewScore(gameName, username, score);
    bestScore = sm.getBestScore(gameName);
    if (bestScore == std::nullopt)
        return false;
    return bestScore->first == username && bestScore->second == score;
}
