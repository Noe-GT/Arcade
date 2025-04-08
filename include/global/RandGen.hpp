/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** RandGen
*/

#ifndef RANDGEN_HPP_
#define RANDGEN_HPP_

#include <random>
#include <type_traits>
#include "global/Exceptions.hpp"

class RandGen
{
    public:
        RandGen():
            _generator(_seed())
        {
        }

        ~RandGen() = default;

        template<typename T>
        T get(const T &min, const T &max)
        {
            if (!std::is_arithmetic_v<T>)
                throw TypeException("Template must be an arithmetic type");
            if constexpr (std::is_integral_v<T>) {
                std::uniform_int_distribution<T> distribution(min, max);
                return distribution(this->_generator);
            }
            if constexpr (std::is_floating_point_v<T>) {
                std::uniform_real_distribution<T> distribution(min, max);
                return distribution(this->_generator);
            }
            throw TypeException("Unknown template type");
        }

    private:
        std::random_device _seed;
        std::mt19937 _generator;
};

#endif /* !RANDGEN_HPP_ */
