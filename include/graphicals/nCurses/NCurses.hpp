/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#ifndef NCURSES_HPP_
#define NCURSES_HPP_

#include "graphicals/IGraphical.hpp"
#include <ncurses.h>

namespace arcade {
    class NCurses : public IGraphical {
        public:
            NCurses();
            ~NCurses();
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;
            static const std::unordered_map<int, Event::Type> eventMap;
            std::unique_ptr<metadata::metadata_t> &getMetadata();

        private:
            void manageMouseEvents(std::queue<Event> &eventQueue);
            void drawLine(int length) const;
            void drawGame(arcade::Data &data);
            void display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs);
            void setMetadata();
            void displayTexts(std::vector<arcade::Text> &texts) const;

            WINDOW *_window;
            int _startx;
            int _starty;
            std::unique_ptr<metadata::metadata_t> _metadata;
    };
}

#endif /* !NCURSES_HPP_ */
