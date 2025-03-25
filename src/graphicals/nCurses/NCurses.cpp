/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

// const std::unordered_map<int, Event::Type> NCurses::eventMap = {
//     {KEY_A, Event::Type::A},
//     {KEY_B, Event::Type::B},
//     {KEY_C, Event::Type::C},
//     {KEY_D, Event::Type::D},
//     {KEY_E, Event::Type::E},
//     {KEY_F, Event::Type::F},
//     {KEY_G, Event::Type::G},
//     {KEY_H, Event::Type::H},
//     {KEY_I, Event::Type::I},
//     {KEY_J, Event::Type::J},
//     {KEY_K, Event::Type::K},
//     {KEY_L, Event::Type::L},
//     {KEY_M, Event::Type::M},
//     {KEY_N, Event::Type::N},
//     {KEY_O, Event::Type::O},
//     {KEY_P, Event::Type::P},
//     {KEY_Q, Event::Type::Q},
//     {KEY_R, Event::Type::R},
//     {KEY_S, Event::Type::S},
//     {KEY_T, Event::Type::T},
//     {KEY_U, Event::Type::U},
//     {KEY_V, Event::Type::V},
//     {KEY_W, Event::Type::W},
//     {KEY_X, Event::Type::X},
//     {KEY_Y, Event::Type::Y},
//     {KEY_Z, Event::Type::Z},
//     {KEY_Up, Event::Type::UP},
//     {KEY_Down, Event::Type::DOWN},
//     {KEY_Left, Event::Type::LEFT},
//     {KEY_Right, Event::Type::RIGHT},
//     {KEY_Delete, Event::Type::DEL},
//     {KEY_Escape, Event::Type::ESCAPE},
//     {KEY_Enter, Event::Type::ENTER},
//     {KEY_Space, Event::Type::SPACE}
// }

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
            printw("%c ", data.getReference(nb).second);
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
