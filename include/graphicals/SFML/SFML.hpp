/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#ifndef SFML_HPP_
#define SFML_HPP_

#include "graphicals/IGraphical.hpp"
#include <SFML/Graphics.hpp>

class SFML: public IGraphical
{
    public:
        SFML();
        ~SFML() = default;
        void runWindow() final;

    private:
        sf::RenderWindow _window;
};

#endif /* !SFML_HPP_ */
