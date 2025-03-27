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
#include "global/Exceptions.hpp"
#include "graphicals/global/Utils.hpp"

namespace arcade {
    class SFML : public IGraphical {
        public:
            static const std::unordered_map<sf::Keyboard::Key, Event::Type> _eventMap;

            SFML();
            ~SFML() = default;
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;

        private:
            sf::Sprite &createChunk(const sf::Vector2f chunkPos, const std::string &filepath);
            sf::RenderWindow _window;
    };
}

#endif /* !SFML_HPP_ */
