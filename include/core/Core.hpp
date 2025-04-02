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
#include "games/IGame.hpp"
#include "graphicals/IGraphical.hpp"
#include "DLLoader.hpp"
#include "core/LibLister.hpp"

namespace arcade {
    class Core
    {
        public:
            Core(const std::string &graphicalLib);
            ~Core() = default;
            std::unique_ptr<IGame> &getGame();
            std::unique_ptr<IGraphical> &getGraphical();
            std::queue<Event> &getEventQueue();
            void run();

        private:
            std::unique_ptr<DLLoader> _graphLoader;
            std::unique_ptr<DLLoader> _gameLoader;
            std::unique_ptr<IGraphical> _graphical;
            std::unique_ptr<IGame> _game;
            std::queue<Event> _eventQueue;
    };
}
#endif /* !CORE_HPP_ */
