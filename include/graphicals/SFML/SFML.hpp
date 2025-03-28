/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#ifndef SFML_HPP_
#define SFML_HPP_

#define FONT_PATH "assets/fonts/feelin_teachy/Feelin_Teachy_TTF.ttf"

#include "graphicals/IGraphical.hpp"
#include <SFML/Graphics.hpp>
#include "global/Exceptions.hpp"
#include "global/Utils.hpp"

namespace arcade {
    class SFML : public IGraphical {
        public:
            static const std::unordered_map<sf::Keyboard::Key, Event::Type> _eventMap;

            SFML();
            ~SFML() = default;
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;
            std::unique_ptr<metadata::metadata_t> &getMetadatas();

        private:
            void setMetadatas();
            void setChunk(const std::string &filepath, const sf::Vector2f &chunkPos);
            void setExtras(const Text &extras);
            std::unique_ptr<metadata::metadata_t> _metadatas;
            sf::RenderWindow _window;
    };
}

#endif /* !SFML_HPP_ */
