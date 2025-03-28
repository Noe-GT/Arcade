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
    #include <map>

namespace arcade {
    class SDL2 : public IGraphical {
        public:
            SDL2();
            ~SDL2();
            void display(Data &data) final;
            void catchEvent(std::queue<Event> &eventQueue) final;
            static const std::unordered_map<SDL_Keycode, Event::Type> _eventMap;
            std::unique_ptr<metadata::metadata_t> &getMetadatas();

        private:
            void setMetadatas();
            std::shared_ptr <SDL_Surface> _surface;
            std::shared_ptr <SDL_Window> _window;
            SDL_Event _event;
            bool _isRunning;
            std::unique_ptr<metadata::metadata_t> _metadatas;
    };
}

#endif /* !SDL2_HPP_ */
