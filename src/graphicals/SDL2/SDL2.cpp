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
    if (TTF_Init() < 0)
        throw LibraryLoadingException("Failed to init SDL_TTF");
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
        throw LibraryLoadingException("Failed to init SDL_Image");
    this->_window = std::shared_ptr<SDL_Window>(
    SDL_CreateWindow("SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
    1200, 900, SDL_WINDOW_SHOWN), SDL_DestroyWindow);
    if (!this->_window)
        throw LibraryLoadingException("Failed to create window SDL2");
    this->_renderer = std::shared_ptr<SDL_Renderer>(
    SDL_CreateRenderer(this->_window.get(), -1, SDL_RENDERER_ACCELERATED),
    SDL_DestroyRenderer);
    if (!this->_renderer)
        throw LibraryLoadingException("Failed to create renderer SDL2");
    this->_isRunning = true;
}

void arcade::SDL2::display(arcade::Data &data)
{
    SDL_Rect pos = {
        static_cast<int>((WINDOW_WIDTH - data.getGameMap()[0].size() * CHUNK_SIZE) / 2),
        static_cast<int>((WINDOW_HEIGHT - data.getGameMap().size() * CHUNK_SIZE) / 2),
        0,
        0
    };
    std::string filepath;
    SDL_SetRenderDrawColor(this->_renderer.get(), 0, 0, 0, 255);
    SDL_RenderClear(this->_renderer.get());
    for (size_t i = 0; i < data.getGameMap().size(); i++) {
        for (size_t j = 0; j < data.getGameMap()[i].size(); j++) {
            filepath = data.getReference(data.getGameMap()[i][j]).first;
            this->setChunk(filepath, pos);
            pos.x += CHUNK_SIZE;
        }
        pos.x -= CHUNK_SIZE * data.getGameMap()[i].size();
        pos.y += CHUNK_SIZE;
    }
    for (size_t i = 0; i < data.getTexts().size(); i++)
        this->setExtras(data.getTexts()[i]);
    SDL_RenderPresent(this->_renderer.get());
}

void arcade::SDL2::setChunk(const std::string &filepath, const SDL_Rect &pos)
{
    SDL_Surface *surface = IMG_Load(filepath.c_str());
    if (!surface)
        throw LoadingException("Can't load file '" + filepath + "'");
    SDL_Texture *texture = SDL_CreateTextureFromSurface(this->_renderer.get(), surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        throw LoadingException("Can't create texture from '" + filepath + "'");
    }
    SDL_Rect destRect = {
        pos.x,
        pos.y,
        CHUNK_SIZE,
        CHUNK_SIZE
        };
    SDL_RenderCopy(this->_renderer.get(), texture, NULL, &destRect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void arcade::SDL2::setExtras(const Text &extras)
{
    TTF_Font *font = TTF_OpenFont(FONT_PATH, extras.getSize());
    if (!font)
        throw LoadingException("Can't load font");
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, extras.getContent().c_str(), color);
    if (!surface) {
        TTF_CloseFont(font);
        throw LoadingException("Can't render text");
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(this->_renderer.get(), surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        TTF_CloseFont(font);
        throw LoadingException("Can't create texture from text");
    }
    SDL_Rect destRect = {
        static_cast<int>(extras.getPosition().first),
        static_cast<int>(extras.getPosition().second),
        surface->w,
        surface->h
    };
    SDL_RenderCopy(this->_renderer.get(), texture, NULL, &destRect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    TTF_CloseFont(font);
}

void arcade::SDL2::catchEvent(std::queue<arcade::Event> &eventQueue) {
    while (SDL_PollEvent(&this->_event)) {
        if (this->_event.type == SDL_QUIT) {
            eventQueue.push(Event::Type::WINDOW_CLOSED);
        }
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