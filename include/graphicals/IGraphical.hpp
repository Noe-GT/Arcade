/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGraphical
*/

#ifndef IGRAPHICAL_HPP_
#define IGRAPHICAL_HPP_

class IGraphical {
    public:
        ~IGraphical() = default;
        virtual void display() const = 0;

    protected:
    private:
};

#endif /* !IGRAPHICAL_HPP_ */
