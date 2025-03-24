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
        void display(Data &data);
        void catchEvent(Data &data);

    private:
        std::shared_ptr<SDL_Surface> _surface;
        std::shared_ptr<SDL_Window> _window;
        SDL_Event _event;
        bool _isRunning;
};

#endif /* !SDL2_HPP_ */
