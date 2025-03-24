/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Event
*/

#include "global/Event.hpp"

Event::Event(Type type, State state, int x, int y) :
_type(type),
_state(state),
_mouseX(x),
_mouseY(y)
{
}

bool Event::isKeyboardEvent() const
{
    if (this->_type == Type::MOUSE_LEFT_CLICK ||
        this->_type == Type::MOUSE_RIGHT_CLICK ||
        this->_type == Type::MOUSE_MOVE)
        return false;
    return true;
}

bool Event::isMouseEvent() const
{
    if (this->_type == Type::MOUSE_LEFT_CLICK ||
        this->_type == Type::MOUSE_RIGHT_CLICK ||
        this->_type == Type::MOUSE_MOVE)
        return true;
    return false;
}

std::pair<int, int> Event::getMousePosition() const
{
    return std::pair(this->_mouseX, this->_mouseY);
}

Event::Type Event::getType() const
{
    return this->_type;
}

Event::State Event::getState() const
{
    return this->_state;
}
