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
    SDL_CreateRenderer(this->_window.get(), -1, 0),
    SDL_DestroyRenderer);
    if (!this->_renderer)
        throw LibraryLoadingException("Failed to create renderer SDL2");
    this->_isRunning = true;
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
    SDL_SetRenderDrawColor(this->_renderer.get(), 0, 0, 0, 255);
    SDL_RenderClear(this->_renderer.get());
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
    SDL_RenderPresent(this->_renderer.get());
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
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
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
    TTF_CloseFont(font);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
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

arcade::SDL2::~SDL2() {
    if (this->_window)
        SDL_DestroyWindow(this->_window.get());
    SDL_Quit();
    TTF_Quit();
    IMG_Quit();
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