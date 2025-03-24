/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGraphical
*/

#ifndef IGRAPHICAL_HPP_
#define IGRAPHICAL_HPP_

class IGraphical
{
    public:
        virtual ~IGraphical() = default;
        virtual void runWindow() = 0;
};

#endif /* !IGRAPHICAL_HPP_ */
