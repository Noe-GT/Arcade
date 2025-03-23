/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-arcade-noe-daniel.gebert
** File description:
** SDL2.cpp
*/

#include "graphicals/SDL2/SDL2.hpp"

SDL2::SDL2(): _surface(nullptr), _window(nullptr) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        throw LibraryLoadingException("Failed to init SDL2");
    this->_window = SDL_CreateWindow("SDL2", SDL_WINDOWPOS_UNDEFINED,
    SDL_WINDOWPOS_UNDEFINED, 1280, 720, SDL_WINDOW_SHOWN);
    if (!_window)
        throw LibraryLoadingException("Failed to create window SDL2");
    this->_isRunning = true;
}

void SDL2::runWindow() {
    SDL_Event event;

    while (this->_isRunning) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                this->_isRunning = false;
        }
    }
}

SDL2::~SDL2() {
    if (this->_window)
        SDL_DestroyWindow(this->_window);
    SDL_Quit();
}

extern "C"
{
    SDL2 *arcadeEntryPoint()
    {
        return new SDL2;
    }
}