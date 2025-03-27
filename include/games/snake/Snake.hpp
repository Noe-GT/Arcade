/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#ifndef SNAKE_HPP_
#define SNAKE_HPP_

#include "games/AGame.hpp"
namespace arcade
{
    class Snake : public arcade::AGame
    {
        public:
            Snake();
            ~Snake() = default;
            void compute(std::queue<arcade::Event> &eventQueue) final;
    };
};

#endif /* !SNAKE_HPP_ */
