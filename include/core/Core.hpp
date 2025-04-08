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
            void handleEvents(std::queue<arcade::Event> &events);
            void handleLibSwitch();
            void libSwitch(arcade::Core::Libtype type, size_t toLoad);
            void menuHandler();

            arcade::LibLister _libLister;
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
