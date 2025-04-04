/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SDL2
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_

    #define FONT_PATH "assets/fonts/feelin_teachy/Feelin_Teachy_TTF.ttf"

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
            std::shared_ptr <SDL_Surface> _surface;
            std::shared_ptr <SDL_Window> _window;
            std::shared_ptr<SDL_Renderer> _renderer;
            SDL_Event _event;
            bool _isRunning;
    };
}

#endif /* !SDL2_HPP_ */
