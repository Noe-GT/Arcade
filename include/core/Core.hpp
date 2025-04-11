/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include <iostream>
#include <memory>
#include "global/Exceptions.hpp"
#include "graphicals/IGraphical.hpp"
#include "DLLoader.hpp"
#include "core/LibLister.hpp"
#include "global/Event.hpp"
#include "games/menu/Menu.hpp"

#define MENU_LIB "arcade_menu.so"
#define LGRAPH arcade::Core::Libtype::GRAPHIC
#define LGAME arcade::Core::Libtype::GAME

namespace arcade {
    class Core
    {
        public:
            enum Libtype {
                GRAPHIC,
                GAME
            };

            Core(const std::string &graphicalLib);
            ~Core() = default;
            std::unique_ptr<IGame> &getGame();
            std::unique_ptr<IGraphical> &getGraphical();
            std::queue<Event> &getEventQueue();
            void run();

        private:
            bool setHighScore(const std::string &gameName, const std::string &playerName, long score);
            bool handleEvents();
            void handleCommands();
            void handleLibSwitch(arcade::Core::Libtype lib, std::string &value);
            void libSwitch(arcade::Core::Libtype type, size_t toLoad);
            size_t libGetNext(arcade::Core::Libtype type);
            void menuHandler();

            arcade::LibLister _libLister;
            size_t _menuLib;
            std::string _playerName;
            std::unique_ptr<DLLoader> _graphLoader;
            std::unique_ptr<DLLoader> _gameLoader;
            std::unique_ptr<IGraphical> _graphical;
            std::unique_ptr<IGame> _game;
            std::queue<Event> _eventQueue;
            size_t _loadedGame;
            size_t _loadedGraphical;
    };
}
#endif /* !CORE_HPP_ */
