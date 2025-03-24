/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Event
*/

#ifndef EVENT_HPP_
#define EVENT_HPP_

class Event
{
    public:
        enum InputEvent
        {
            CLOSE_WINDOW,
            LEFT_CLICK,
            RIGHT_CLICK,
            UP_ARROW,
            DOWN_ARROW,
            LEFT_ARROW,
            RIGHT_ARROW,
        };

        Event();
        ~Event() = default;

    private:
        int _x;
        int _y;
};

#endif /* !EVENT_HPP_ */
