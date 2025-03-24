/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

NCurses::NCurses() : 
_window(initscr())
{
    noecho();
    keypad(this->_window, TRUE);
    
}

NCurses::~NCurses()
{
    endwin();
}

void NCurses::display(Data &data)
{
    clear();
    for (std::vector vect : data.getGameMap()) {
        for (int nb : vect)
            printw("%d ", nb);
        printw("\n");
    }
    refresh();
    getch();
    (void)data;
}

void NCurses::catchEvent(Data &data)
{
    (void)data;
    // int event = wgetch(this->_window);
}

extern "C"
{
    NCurses *arcadeEntryPoint()
    {
        return new NCurses;
    }
}
