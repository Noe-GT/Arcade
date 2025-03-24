/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

NCurses::NCurses() : _window(initscr())
{
    this->_data  = {{1,1,1}, {2,2,2}, {3,3,3}};
}

NCurses::~NCurses()
{
    endwin();
}

void NCurses::runWindow()
{
    clear();
    for (std::vector vect : this->_data) {
        for (int nb : vect)
            printw("%d ", nb);
        printw("\n");
    }
    refresh();
    getch();
}

extern "C"
{
    NCurses *arcadeEntryPoint()
    {
        return new NCurses;
    }
}
