/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Event
*/

#include "global/Event.hpp"

arcade::Event::Event(Type type, int x, int y) :
_type(type),
_mouseX(x),
_mouseY(y)
{
}

bool arcade::Event::isKeyboardEvent() const
{
    if (this->_type == Type::MOUSE_LEFT_CLICK ||
        this->_type == Type::MOUSE_RIGHT_CLICK ||
        this->_type == Type::MOUSE_MOVE)
        return false;
    return true;
}

bool arcade::Event::isMouseEvent() const
{
    if (this->_type == Type::MOUSE_LEFT_CLICK ||
        this->_type == Type::MOUSE_RIGHT_CLICK ||
        this->_type == Type::MOUSE_MOVE)
        return true;
    return false;
}

std::pair<int, int> arcade::Event::getMousePosition() const
{
    return std::pair(this->_mouseX, this->_mouseY);
}

arcade::Event::Type arcade::Event::getType() const
{
    return this->_type;
}
