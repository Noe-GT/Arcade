/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

NCurses::NCurses() : _window(initscr())
{
    noecho();
    keypad(this->_window, TRUE);
    this->_data  = {{1,1,1}, {2,2,2}, {3,3,3}};
}

NCurses::~NCurses()
{
    endwin();
}

void NCurses::display(Data &data)
{
    clear();
    for (std::vector vect : this->_data) {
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
    // std::queue<Event> &e_queue = data.getEventsQueue();
    
    // switch (event)
    // {
    // case KEY_UP:
    //     e_queue.push(Event())
    //     break;
    
    // default:
    //     break;
    // }
}

extern "C"
{
    NCurses *arcadeEntryPoint()
    {
        return new NCurses;
    }
}
