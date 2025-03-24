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

class NCurses : public IGraphical
{
    public:
        NCurses();
        ~NCurses();
        void display(Data &data) final;
        void catchEvent(Data &data) final;
    private:
        WINDOW *_window;
        // const std::map<int, Event::Type> _typeMap = {
        //     {KEY_MOUSE}
        // }
};

#endif /* !NCURSES_HPP_ */
