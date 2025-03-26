/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Event
*/

#ifndef EVENT_HPP_
#define EVENT_HPP_

#include <utility>

namespace arcade
{
    class Event
    {
        public:
            enum class Type
            {
                WINDOW_CLOSED,
                A, B, C, D, E, F, G, H, I, J, K, L, M,
                N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
                UP, DOWN, LEFT, RIGHT,
                SHIFT, CTRL, TAB,
                ESCAPE, ENTER, SPACE, DEL,
                MOUSE_LEFT_CLICK,
                MOUSE_RIGHT_CLICK,
                MOUSE_MOVE,
                UNKNOWN
            };

            Event(Type type, int x = -1, int y = -1);
            ~Event() = default;
            Type getType() const;
            std::pair<int, int> &getMousePosition();
            bool isKeyboardEvent() const;
            bool isMouseEvent() const;

        private:
            Type _type;
            std::pair<int, int> _mousePos;
    };
}

#endif /* !EVENT_HPP_ */
