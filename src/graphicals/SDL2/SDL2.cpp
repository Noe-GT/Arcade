/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-arcade-noe-daniel.gebert
** File description:
** SDL2.cpp
*/

#include "graphicals/SDL2/SDL2.hpp"

const std::unordered_map<SDL_Keycode, arcade::Event::Type> arcade::SDL2::_eventMap = {
    {SDLK_a, Event::Type::A},
    {SDLK_b, Event::Type::B},
    {SDLK_c, Event::Type::C},
    {SDLK_d, Event::Type::D},
    {SDLK_e, Event::Type::E},
    {SDLK_f, Event::Type::F},
    {SDLK_g, Event::Type::G},
    {SDLK_h, Event::Type::H},
    {SDLK_i, Event::Type::I},
    {SDLK_j, Event::Type::J},
    {SDLK_k, Event::Type::K},
    {SDLK_l, Event::Type::L},
    {SDLK_m, Event::Type::M},
    {SDLK_n, Event::Type::N},
    {SDLK_o, Event::Type::O},
    {SDLK_p, Event::Type::P},
    {SDLK_q, Event::Type::Q},
    {SDLK_r, Event::Type::R},
    {SDLK_s, Event::Type::S},
    {SDLK_t, Event::Type::T},
    {SDLK_u, Event::Type::U},
    {SDLK_v, Event::Type::V},
    {SDLK_w, Event::Type::W},
    {SDLK_x, Event::Type::X},
    {SDLK_y, Event::Type::Y},
    {SDLK_z, Event::Type::Z},
    {SDLK_UP, Event::Type::UP},
    {SDLK_DOWN, Event::Type::DOWN},
    {SDLK_LEFT, Event::Type::LEFT},
    {SDLK_RIGHT, Event::Type::RIGHT},
    {SDLK_DELETE, Event::Type::DEL},
    {SDLK_ESCAPE, Event::Type::ESCAPE},
    {SDLK_RETURN, Event::Type::ENTER},
    {SDLK_SPACE, Event::Type::SPACE}
};

arcade::SDL2::SDL2() {
    this->setMetadata();
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        throw LibraryLoadingException("Failed to init SDL2");
    this->_window = std::shared_ptr<SDL_Window>(
    SDL_CreateWindow("SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
    1200, 900, SDL_WINDOW_SHOWN), SDL_DestroyWindow);
    if (!this->_window)
        throw LibraryLoadingException("Failed to create window SDL2");
    this->_isRunning = true;
}

void arcade::SDL2::display(arcade::Data &data)
{
    (void)data;
}

// void arcade::SDL2::display(arcade::Data &data) {
//     while (this->_isRunning) {
//         SDL2::catchEvent(data);
//     }
// }

void arcade::SDL2::catchEvent(std::queue<arcade::Event> &eventQueue) {
    while (SDL_PollEvent(&this->_event)) {
        if (this->_event.type == SDL_KEYDOWN) {
            SDL_Keycode code = this->_event.key.keysym.sym;
            auto it = this->_eventMap.find(code);
            if (it != this->_eventMap.end()) {
                eventQueue.push(Event(this->_eventMap.at(code)));
            }
        }
        if (this->_event.type == SDL_MOUSEBUTTONDOWN) {
            if (this->_event.button.button == SDL_BUTTON_LEFT)
                eventQueue.push(Event(Event::Type::MOUSE_LEFT_CLICK, this->_event.button.x, this->_event.button.y));
            if (this->_event.button.button == SDL_BUTTON_RIGHT)
                eventQueue.push(Event(Event::Type::MOUSE_RIGHT_CLICK, this->_event.button.x, this->_event.button.y));
        }
    }
}

std::unique_ptr<arcade::metadata::metadata_t> &arcade::SDL2::getMetadata()
{
    return this->_metadata;
}

void arcade::SDL2::setMetadata()
{
    this->_metadata = std::make_unique<metadata::metadata_t>();
    this->_metadata->libName = "arcade_sdl2.so";
    this->_metadata->name = "SDL2";
    this->_metadata->type = arcade::metadata::GRAPHICAL;
}

arcade::SDL2::~SDL2() {
    if (this->_window)
        SDL_DestroyWindow(this->_window.get());
    SDL_Quit();
}

extern "C"
{
    arcade::metadata::metadata_t *getLibMetadata()
    {
        arcade::SDL2 tmp;

        return new arcade::metadata::metadata_t(*tmp.getMetadata());
    }

    arcade::IGraphical *getLibEntryPoint()
    {
        return new arcade::SDL2;
    }
}