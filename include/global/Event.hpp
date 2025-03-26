/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Event
*/

#ifndef EVENT_HPP_
#define EVENT_HPP_

#include <utility>

namespace arcade {
    class Event {
        public:
            enum class Type {
                A, B, C, D, E, F, G, H, I, J, K, L, M,
                N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
                UP, DOWN, LEFT, RIGHT,
                ESCAPE, ENTER, SPACE, DEL,
                MOUSE_LEFT_CLICK,
                MOUSE_RIGHT_CLICK,
                MOUSE_MOVE,
                UNKNOWN
            };
            Event(Type type, int x = -1, int y = -1);
            Type getType() const;
            std::pair<int, int> getMousePosition() const;
            bool isKeyboardEvent() const;
            bool isMouseEvent() const;
        private:
            Type _type;
            int _mouseX;
            int _mouseY;
    };
}

#endif /* !EVENT_HPP_ */
