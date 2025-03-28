/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "games/AGame.hpp"

namespace arcade
{
    class Minesweeper : public AGame
    {
        public:
            Minesweeper();
            ~Minesweeper() = default;
            void compute(std::vector<Event> &eventQueue) final;
    };
}

#endif /* !MINESWEEPER_HPP_ */
