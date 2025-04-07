/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** AGraphical
*/

#ifndef AGRAPHICAL_HPP_
#define AGRAPHICAL_HPP_

#include "graphicals/IGraphical.hpp"

namespace arcade
{
    class AGraphical : public IGraphical
    {
        public:
            AGraphical();
            ~AGraphical() = default;

        protected:
            size_t _matrixWidth;
            size_t _matrixHeight;
    };
}

#endif /* !AGRAPHICAL_HPP_ */
