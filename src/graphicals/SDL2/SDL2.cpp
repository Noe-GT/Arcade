/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-arcade-noe-daniel.gebert
** File description:
** SDL2.cpp
*/

#include "graphicals/SDL2/SDL2.hpp"

SDL2::SDL2() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        throw LibraryLoadingException("Failed to init SDL2");
    this->_window = std::shared_ptr<SDL_Window>(
    SDL_CreateWindow("SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
    1280, 720, SDL_WINDOW_SHOWN), SDL_DestroyWindow);
    if (!this->_window)
        throw LibraryLoadingException("Failed to create window SDL2");
    this->_isRunning = true;
}

void SDL2::display(Data &data) {
    (void)data;
    while (this->_isRunning) {
        while (SDL_PollEvent(&this->_event)) {
            if (this->_event.type == SDL_QUIT)
                this->_isRunning = false;
        }
    }
}

void SDL2::catchEvent(Data &data) {
    (void)data;
}

SDL2::~SDL2() {
    if (this->_window)
        SDL_DestroyWindow(this->_window.get());
    SDL_Quit();
}

extern "C"
{
    IGraphical *arcadeEntryPoint()
    {
        return new SDL2;
    }
}