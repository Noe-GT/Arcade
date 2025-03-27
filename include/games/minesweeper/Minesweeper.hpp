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
    class Minesweeper
    {
        public:
            Minesweeper();
            ~Minesweeper() = default;
            void compute();
    };
}

#endif /* !MINESWEEPER_HPP_ */
