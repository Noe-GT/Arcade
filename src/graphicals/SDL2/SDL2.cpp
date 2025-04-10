/*
** EPITECH PROJECT, 2025
** B-OOP-400-LYN-4-1-arcade-noe-daniel.gebert
** File description:
** SDL2.cpp
*/

#include "graphicals/SDL2/SDL2.hpp"

const std::unordered_map<SDL_Keycode, arcade::Event::Type> arcade::SDL2::_eventMap = {
    {SDLK_KP_0, Event::Type::NUMPAD0},
    {SDLK_KP_1, Event::Type::NUMPAD1},
    {SDLK_KP_2, Event::Type::NUMPAD2},
    {SDLK_KP_3, Event::Type::NUMPAD3},
    {SDLK_KP_4, Event::Type::NUMPAD4},
    {SDLK_KP_5, Event::Type::NUMPAD5},
    {SDLK_KP_6, Event::Type::NUMPAD6},
    {SDLK_KP_7, Event::Type::NUMPAD7},
    {SDLK_KP_8, Event::Type::NUMPAD8},
    {SDLK_KP_9, Event::Type::NUMPAD9},
    {SDLK_0, Event::Type::NUM0},
    {SDLK_1, Event::Type::NUM1},
    {SDLK_2, Event::Type::NUM2},
    {SDLK_3, Event::Type::NUM3},
    {SDLK_4, Event::Type::NUM4},
    {SDLK_5, Event::Type::NUM5},
    {SDLK_6, Event::Type::NUM6},
    {SDLK_7, Event::Type::NUM7},
    {SDLK_8, Event::Type::NUM8},
    {SDLK_9, Event::Type::NUM9},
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
    {SDLK_PAGEUP, Event::Type::PAGE_UP},
    {SDLK_PAGEDOWN, Event::Type::PAGE_DOWN},
    {SDLK_ESCAPE, Event::Type::ESCAPE},
    {SDLK_RETURN, Event::Type::ENTER},
    {SDLK_SPACE, Event::Type::SPACE},
    {SDLK_DELETE, Event::Type::DEL},
    {SDLK_TAB, Event::Type::TAB},
    {SDLK_F1, Event::Type::F1},
    {SDLK_F2, Event::Type::F2},
    {SDLK_F3, Event::Type::F3},
    {SDLK_F4, Event::Type::F4},
    {SDLK_F5, Event::Type::F5},
    {SDLK_F6, Event::Type::F6},
    {SDLK_F7, Event::Type::F7},
    {SDLK_F8, Event::Type::F8},
    {SDLK_F9, Event::Type::F9},
    {SDLK_F10, Event::Type::F10},
    {SDLK_F11, Event::Type::F11},
    {SDLK_F12, Event::Type::F12},
    {SDLK_F13, Event::Type::F13},
    {SDLK_F14, Event::Type::F14},
    {SDLK_F15, Event::Type::F15}
};

arcade::SDL2::SDL2()
{
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
        throw LibraryLoadingException("Failed to init SDL2");
    if (TTF_Init() < 0)
        throw LibraryLoadingException("Failed to init SDL_TTF");
    this->_window = SDL_CreateWindow("SDL2", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!this->_window)
        throw LibraryLoadingException("Failed to create window SDL2");
    this->_renderer = SDL_CreateRenderer(this->_window, -1, SDL_RENDERER_ACCELERATED);
    if (!this->_renderer)
        throw LibraryLoadingException("Failed to create renderer SDL2");
    this->_isRunning = true;
}

arcade::SDL2::~SDL2() {
    SDL_DestroyRenderer(this->_renderer);
    SDL_DestroyWindow(this->_window);
    TTF_Quit();
    SDL_Quit();
}

void arcade::SDL2::display(arcade::Data &data)
{
    if (data.getGameMap().empty()) {
        this->_matrixWidth = 0;
        this->_matrixHeight = 0;
    } else {
        this->_matrixWidth = data.getGameMap()[0].size();
        this->_matrixHeight = data.getGameMap().size();
    }
    SDL_Rect pos = {
        static_cast<int>((WINDOW_WIDTH - this->_matrixWidth * CHUNK_SIZE) / 2),
        static_cast<int>((WINDOW_HEIGHT - this->_matrixHeight * CHUNK_SIZE) / 2),
        0,
        0
    };
    std::string filepath;
    SDL_SetRenderDrawColor(this->_renderer, 0, 0, 0, 255);
    SDL_RenderClear(this->_renderer);
    for (size_t i = 0; i < this->_matrixHeight; i++) {
        for (size_t j = 0; j < this->_matrixWidth; j++) {
            filepath = data.getReference(data.getGameMap()[i][j]).first;
            this->setChunk(filepath, pos);
            pos.x += CHUNK_SIZE;
        }
        pos.x -= CHUNK_SIZE * this->_matrixWidth;
        pos.y += CHUNK_SIZE;
    }
    for (size_t i = 0; i < data.getTexts().size(); i++)
        this->setExtras(data.getTexts()[i]);
    SDL_RenderPresent(this->_renderer);
}

std::pair<int, int> arcade::SDL2::getTilePosFromMouseClick(const int mouseX, const int mouseY)
{
    int x1 = (WINDOW_WIDTH - this->_matrixWidth * CHUNK_SIZE) / 2;
    int y1 = (WINDOW_HEIGHT - this->_matrixHeight * CHUNK_SIZE) / 2;
    int x2 = WINDOW_WIDTH - x1;
    int y2 = WINDOW_HEIGHT - y1;
    int tileX;
    int tileY;

    // check if the mouse click isn't outside the window range
    if (!(mouseX >= 0 && mouseX <= WINDOW_WIDTH && mouseY >= 0 && mouseY <= WINDOW_HEIGHT))
        return std::pair<int, int>(-1, -1);
    // check if the mouse click is somewhere on the grid
    if (!(mouseX >= x1 && mouseX <= x2 && mouseY >= y1 && mouseY <= y2))
        return std::pair<int, int>(-1, -1);
    tileX = (mouseX - x1) / CHUNK_SIZE;
    tileY = (mouseY - y1) / CHUNK_SIZE;
    // check if the output tile coords is in range
    if (tileX < 0 || tileX >= static_cast<int>(this->_matrixWidth) || tileY < 0 || tileY >= static_cast<int>(this->_matrixHeight))
        return std::pair<int, int>(-1, -1);
    return std::pair<int, int>(tileX, tileY);
}

void arcade::SDL2::setChunk(const std::string &filepath, const SDL_Rect &pos)
{
    this->_chunkSurface = IMG_Load(filepath.c_str());
    if (!this->_chunkSurface)
        throw LoadingException("Can't load file '" + filepath + "'");
    this->_chunkTexture = SDL_CreateTextureFromSurface(this->_renderer, this->_chunkSurface);
    if (!this->_chunkTexture) {
        SDL_FreeSurface(this->_chunkSurface);
        throw LoadingException("Can't create texture from '" + filepath + "'");
    }
    SDL_Rect destRect = {
        pos.x,
        pos.y,
        CHUNK_SIZE,
        CHUNK_SIZE
    };
    SDL_RenderCopy(this->_renderer, this->_chunkTexture, NULL, &destRect);
    SDL_FreeSurface(this->_chunkSurface);
    SDL_DestroyTexture(this->_chunkTexture);
}

void arcade::SDL2::setExtras(const Text &extras)
{
    this->_font = TTF_OpenFont(FONT_PATH, extras.getSize());
    if (!this->_font)
        throw LoadingException("Can't load font");
    SDL_Color color = {255, 255, 255, 255};
    this->_extraSurface = TTF_RenderText_Solid(this->_font, extras.getContent().c_str(), color);
    if (!this->_extraSurface) {
        TTF_CloseFont(this->_font);
        throw LoadingException("Can't render text");
    }
    this->_extraTexture = SDL_CreateTextureFromSurface(this->_renderer, this->_extraSurface);
    if (!this->_extraTexture) {
        TTF_CloseFont(this->_font);
        SDL_FreeSurface(this->_extraSurface);
        throw LoadingException("Can't create texture from text");
    }
    SDL_Rect destRect = {
        static_cast<int>(extras.getPosition().first),
        static_cast<int>(extras.getPosition().second),
        this->_extraSurface->w,
        this->_extraSurface->h
    };
    SDL_RenderCopy(this->_renderer, this->_extraTexture, NULL, &destRect);
    SDL_DestroyTexture(this->_extraTexture);
    SDL_FreeSurface(this->_extraSurface);
    TTF_CloseFont(this->_font);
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
            std::pair<int, int> chunkPos = this->getTilePosFromMouseClick(this->_event.button.x, this->_event.button.y);
            if (this->_event.button.button == SDL_BUTTON_LEFT)
                eventQueue.push(Event(Event::Type::MOUSE_LEFT_CLICK, chunkPos.first, chunkPos.second));
            if (this->_event.button.button == SDL_BUTTON_RIGHT)
                eventQueue.push(Event(Event::Type::MOUSE_RIGHT_CLICK, chunkPos.first, chunkPos.second));
        }
    }
}

extern "C"
{
    bool *isGame()
    {
        return new bool(false);
    }

    arcade::IGraphical *getLibEntryPoint()
    {
        return new arcade::SDL2;
    }
}

