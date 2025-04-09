/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#ifndef NCURSES_HPP_
#define NCURSES_HPP_

#include "graphicals/AGraphical.hpp"
#include <ncurses.h>

namespace arcade {
    class NCurses : public AGraphical {
        public:
            NCurses();
            ~NCurses();
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;
            static const std::unordered_map<int, Event::Type> eventMap;

        private:
            void manageMouseEvents(std::queue<Event> &eventQueue);
            void drawLine(int length) const;
            void drawMap(arcade::Data &data);
            void display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs) const;
            void displayTexts(std::vector<arcade::Text> &texts);
            std::pair<int, int> getTilePosFromMouseClick(const int mouseX, const int mouseY);

            WINDOW *_window;
            std::pair<size_t, size_t> _startPos;
            std::pair<size_t, size_t> _mapPos;
            size_t _textsN;
    };
}

#endif /* !NCURSES_HPP_ */
