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

        private:
            void manageMouseEvents(std::queue<Event> &eventQueue);
            void drawLine(int length) const;
            void drawGame(arcade::Data &data);
            void display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs) const;
            void displayTexts(std::vector<arcade::Text> &texts, int &line);

            WINDOW *_window;
            int _startx;
            int _starty;
            int _textsN;
    };
}

#endif /* !NCURSES_HPP_ */
