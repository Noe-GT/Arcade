/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SDL2
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_

    #include "../IGraphical.hpp"
    #include "global/Exceptions.hpp"
    #include <SDL2/SDL.h>
    #include <memory>
    #include <iostream>

class SDL2 : public IGraphical {
    public:
        SDL2();
        ~SDL2();
        void runWindow() final;

    private:
        SDL_Surface *_surface;
        SDL_Window *_window;
        bool _isRunning;
};

#endif /* !SDL2_HPP_ */
