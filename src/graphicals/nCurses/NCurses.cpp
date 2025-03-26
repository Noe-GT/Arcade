/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

const std::unordered_map<int, arcade::Event::Type> arcade::NCurses::eventMap = {
    {'a', Event::Type::A},
    {'b', Event::Type::B},
    {'c', Event::Type::C},
    {'d', Event::Type::D},
    {'e', Event::Type::E},
    {'f', Event::Type::F},
    {'g', Event::Type::G},
    {'h', Event::Type::H},
    {'i', Event::Type::I},
    {'j', Event::Type::J},
    {'k', Event::Type::K},
    {'l', Event::Type::L},
    {'m', Event::Type::M},
    {'n', Event::Type::N},
    {'o', Event::Type::O},
    {'p', Event::Type::P},
    {'q', Event::Type::Q},
    {'r', Event::Type::R},
    {'s', Event::Type::S},
    {'t', Event::Type::T},
    {'u', Event::Type::U},
    {'v', Event::Type::V},
    {'w', Event::Type::W},
    {'x', Event::Type::X},
    {'y', Event::Type::Y},
    {'z', Event::Type::Z},
    {KEY_UP, Event::Type::UP},
    {KEY_DOWN, Event::Type::DOWN},
    {KEY_LEFT, Event::Type::LEFT},
    {KEY_RIGHT, Event::Type::RIGHT},
    {KEY_DL, Event::Type::DEL},
    {666666666, Event::Type::ESCAPE},
    {KEY_ENTER, Event::Type::ENTER},
    {KEY_F0, Event::Type::SPACE}
};

arcade::NCurses::NCurses() :
_window(initscr())
{
    noecho();
    keypad(this->_window, TRUE);
    
}

arcade::NCurses::~NCurses()
{
    endwin();
}

void arcade::NCurses::display(arcade::Data &data)
{
    clear();
    for (std::vector vect : data.getGameMap()) {
        for (int nb : vect)
            printw("%c ", data.getReference(nb).second);
        printw("\n");
    }
    refresh();
}

void arcade::NCurses::manageMouseEvents(arcade::Data &data)
{
    MEVENT mEvent;

    if (getmouse(&mEvent) == OK) 
        { 
            if(mEvent.bstate & BUTTON1_PRESSED)
            {
                data.pushEvent(arcade::Event(Event::Type::MOUSE_RIGHT_CLICK));
            } 
            else if(mEvent.bstate & BUTTON2_PRESSED)
            {
                data.pushEvent(arcade::Event(Event::Type::MOUSE_LEFT_CLICK));
            } 
        } 
}

void arcade::NCurses::catchEvent(arcade::Data &data)
{
    int event = wgetch(this->_window);

    if (event == KEY_MOUSE)
        this->manageMouseEvents(data);
    else
        data.pushEvent(arcade::Event(this->eventMap.at(event)));
}

extern "C"
{
    std::string *getLibType()
    {
        return new std::string("graphical");
    }

    arcade::IGraphical *arcadeEntryPoint()
    {
        return new arcade::NCurses;
    }
}
