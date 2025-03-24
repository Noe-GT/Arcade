/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGame
*/

#ifndef IGAME_HPP_
#define IGAME_HPP_

#include "global/Data.hpp"

class IGame
{
    public:
        virtual ~IGame() = default;
        virtual Data &compute(Data &data) = 0;
};

#endif /* !IGAME_HPP_ */
