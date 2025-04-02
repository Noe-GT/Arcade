/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGame
*/

#ifndef IGAME_HPP_
#define IGAME_HPP_

#include "global/Data.hpp"
#include "global/Metadata.hpp"
#include "global/Exceptions.hpp"
#include <memory>

namespace arcade {
    class IGame
    {
        public:
            virtual ~IGame() = default;
            virtual void compute(std::queue<arcade::Event> &eventQueue) = 0;
            virtual Data &getData() = 0;
    };
};

#endif /* !IGAME_HPP_ */
