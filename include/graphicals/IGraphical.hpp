/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGraphical
*/

#ifndef IGRAPHICAL_HPP_
#define IGRAPHICAL_HPP_

#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <utility>
#include <string>
#include <queue>
#include <unordered_map>
#include "global/Data.hpp"
#include "global/Metadata.hpp"

namespace arcade {
    class IGraphical
    {
        public:
            virtual ~IGraphical() = default;
            virtual void display(Data &data) = 0;
            virtual void catchEvent(std::queue<Event> &eventQueue) = 0;
    };
};

#endif /* !IGRAPHICAL_HPP_ */
