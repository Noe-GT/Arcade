/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SDL2
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_

    #include "graphicals/AGraphical.hpp"
    #include "global/Exceptions.hpp"
    #include "global/Utils.hpp"
    #include <SDL2/SDL.h>
    #include <SDL2/SDL_ttf.h>
    #include <SDL2/SDL_image.h>
    #include <memory>
    #include <iostream>
    #include <map>

namespace arcade {
    class SDL2 : public AGraphical {
        public:
            SDL2();
            ~SDL2();
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;
            static const std::unordered_map<SDL_Keycode, Event::Type> _eventMap;

        private:
            void setChunk(const std::string &filepath, const SDL_Rect &pos);
            void setExtras(const Text &extras);
            std::pair<int, int> getTilePosFromMouseClick(const int mouseX, const int mouseY);
            SDL_Window *_window;
            SDL_Renderer *_renderer;
            SDL_Event _event;
            TTF_Font *_font;
            SDL_Surface *_extraSurface;
            SDL_Surface *_chunkSurface;
            SDL_Texture *_extraTexture;
            SDL_Texture *_chunkTexture;
            bool _isRunning;
    };
}

#endif /* !SDL2_HPP_ */
