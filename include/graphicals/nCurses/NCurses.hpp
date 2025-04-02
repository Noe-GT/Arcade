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
            void manageMouseEvents(std::queue<Event> &eventQueue);
            std::unique_ptr<metadata::metadata_t> &getMetadata();

        private:
            void display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs);
            void setMetadata();
            std::unique_ptr<metadata::metadata_t> _metadata;
            WINDOW *_window;
    };
}

#endif /* !NCURSES_HPP_ */
