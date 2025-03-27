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
                WINDOW_CLOSED,
                WIN, LOSE,
                PREV_GLIB, NEXT_GLIB,
                PREV_GAME, NEXT_GAME,
                NUMPAD0, NUMPAD1, NUMPAD2, NUMPAD3, NUMPAD4, NUMPAD5, NUMPAD6, NUMPAD7, NUMPAD8, NUMPAD9,
                NUM0, NUM1, NUM2, NUM3, NUM4, NUM5, NUM6, NUM7, NUM8, NUM9,
                A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
                UP, DOWN, LEFT, RIGHT,
                PAGE_UP, PAGE_DOWN,
                ESCAPE, ENTER, SPACE, DEL, TAB,
                LSHIFT, RSHIFT,
                LCTRL, RCTRL,
                LALT, RALT,
                F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, F13, F14, F15,
                MOUSE_LEFT_CLICK, MOUSE_RIGHT_CLICK, MOUSE_MOVE
            };

            Event(Type type, int x = -1, int y = -1);
            ~Event() = default;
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
