/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SFML
*/

#include "graphicals/SFML/SFML.hpp"
#include <iostream>

const std::unordered_map<sf::Keyboard::Key, arcade::Event::Type> arcade::SFML::_eventMap = {
    {sf::Keyboard::Numpad0, Event::Type::NUMPAD0},
    {sf::Keyboard::Numpad1, Event::Type::NUMPAD1},
    {sf::Keyboard::Numpad2, Event::Type::NUMPAD2},
    {sf::Keyboard::Numpad3, Event::Type::NUMPAD3},
    {sf::Keyboard::Numpad4, Event::Type::NUMPAD4},
    {sf::Keyboard::Numpad5, Event::Type::NUMPAD5},
    {sf::Keyboard::Numpad6, Event::Type::NUMPAD6},
    {sf::Keyboard::Numpad7, Event::Type::NUMPAD7},
    {sf::Keyboard::Numpad8, Event::Type::NUMPAD8},
    {sf::Keyboard::Numpad9, Event::Type::NUMPAD9},
    {sf::Keyboard::Num0, Event::Type::NUM0},
    {sf::Keyboard::Num1, Event::Type::NUM1},
    {sf::Keyboard::Num2, Event::Type::NUM2},
    {sf::Keyboard::Num3, Event::Type::NUM3},
    {sf::Keyboard::Num4, Event::Type::NUM4},
    {sf::Keyboard::Num5, Event::Type::NUM5},
    {sf::Keyboard::Num6, Event::Type::NUM6},
    {sf::Keyboard::Num7, Event::Type::NUM7},
    {sf::Keyboard::Num8, Event::Type::NUM8},
    {sf::Keyboard::Num9, Event::Type::NUM9},
    {sf::Keyboard::A, Event::Type::A},
    {sf::Keyboard::B, Event::Type::B},
    {sf::Keyboard::C, Event::Type::C},
    {sf::Keyboard::D, Event::Type::D},
    {sf::Keyboard::E, Event::Type::E},
    {sf::Keyboard::F, Event::Type::F},
    {sf::Keyboard::G, Event::Type::G},
    {sf::Keyboard::H, Event::Type::H},
    {sf::Keyboard::I, Event::Type::I},
    {sf::Keyboard::J, Event::Type::J},
    {sf::Keyboard::K, Event::Type::K},
    {sf::Keyboard::L, Event::Type::L},
    {sf::Keyboard::M, Event::Type::M},
    {sf::Keyboard::N, Event::Type::N},
    {sf::Keyboard::O, Event::Type::O},
    {sf::Keyboard::P, Event::Type::P},
    {sf::Keyboard::Q, Event::Type::Q},
    {sf::Keyboard::R, Event::Type::R},
    {sf::Keyboard::S, Event::Type::S},
    {sf::Keyboard::T, Event::Type::T},
    {sf::Keyboard::U, Event::Type::U},
    {sf::Keyboard::V, Event::Type::V},
    {sf::Keyboard::W, Event::Type::W},
    {sf::Keyboard::X, Event::Type::X},
    {sf::Keyboard::Y, Event::Type::Y},
    {sf::Keyboard::Z, Event::Type::Z},
    {sf::Keyboard::Up, Event::Type::UP},
    {sf::Keyboard::Down, Event::Type::DOWN},
    {sf::Keyboard::Left, Event::Type::LEFT},
    {sf::Keyboard::Right, Event::Type::RIGHT},
    {sf::Keyboard::PageUp, Event::Type::PAGE_UP},
    {sf::Keyboard::PageDown, Event::Type::PAGE_DOWN},
    {sf::Keyboard::Escape, Event::Type::ESCAPE},
    {sf::Keyboard::Enter, Event::Type::ENTER},
    {sf::Keyboard::Space, Event::Type::SPACE},
    {sf::Keyboard::Delete, Event::Type::DEL},
    {sf::Keyboard::Tab, Event::Type::TAB},
    {sf::Keyboard::F1, Event::Type::F1},
    {sf::Keyboard::F2, Event::Type::F2},
    {sf::Keyboard::F3, Event::Type::F3},
    {sf::Keyboard::F4, Event::Type::F4},
    {sf::Keyboard::F5, Event::Type::F5},
    {sf::Keyboard::F6, Event::Type::F6},
    {sf::Keyboard::F7, Event::Type::F7},
    {sf::Keyboard::F8, Event::Type::F8},
    {sf::Keyboard::F9, Event::Type::F9},
    {sf::Keyboard::F10, Event::Type::F10},
    {sf::Keyboard::F11, Event::Type::F11},
    {sf::Keyboard::F12, Event::Type::F12},
    {sf::Keyboard::F13, Event::Type::F13},
    {sf::Keyboard::F14, Event::Type::F14},
    {sf::Keyboard::F15, Event::Type::F15},
};

arcade::SFML::SFML():
    _window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "SFML", sf::Style::Titlebar | sf::Style::Close)
{
    this->_window.setFramerateLimit(60);
}

arcade::SFML::~SFML()
{
    // this->_window.close();
}

void arcade::SFML::display(Data &data)
{
    sf::Vector2f pos;
    std::string filepath;

    if (data.getGameMap().empty()) {
        this->_matrixWidth = 0;
        this->_matrixHeight = 0;
    } else {
        this->_matrixWidth = data.getGameMap()[0].size();
        this->_matrixHeight = data.getGameMap().size();
    }
    pos = sf::Vector2f(
        (WINDOW_WIDTH - this->_matrixWidth * CHUNK_SIZE) / 2,
        (WINDOW_HEIGHT - this->_matrixHeight * CHUNK_SIZE) / 2
    );
    this->_window.clear(sf::Color::Black);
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
    this->_window.display();
}

void arcade::SFML::setChunk(const std::string &filepath, const sf::Vector2f &chunkPos)
{
    sf::Texture texture;
    sf::Vector2u textureSize;
    sf::Sprite chunk;

    if (!texture.loadFromFile(filepath))
        throw LoadingException("Can't load file '" + filepath + "'");
    textureSize = texture.getSize();
    chunk.setTexture(texture);
    chunk.setScale(sf::Vector2f(textureSize.x / CHUNK_SIZE, textureSize.y / CHUNK_SIZE));
    chunk.setPosition(chunkPos);
    this->_window.draw(chunk);
}

void arcade::SFML::setExtras(const Text &extras)
{
    sf::Font font;

    if (!font.loadFromFile(FONT_PATH))
        throw LoadingException("Can't load font");
    sf::Text text(extras.getContent(), font, extras.getSize());
    text.setPosition(sf::Vector2f(extras.getPosition().first, extras.getPosition().second));
    this->_window.draw(text);
}

std::pair<int, int> arcade::SFML::getTilePosFromMouseClick(const int mouseX, const int mouseY)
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

void arcade::SFML::catchEvent(std::queue<arcade::Event> &eventQueue)
{
    sf::Event event;
    std::pair<int, int> chunkPos;

    while (this->_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            this->_window.close();
            eventQueue.push(arcade::Event(arcade::Event::Type::WINDOW_CLOSED));
        } else if (event.type == sf::Event::MouseButtonPressed) {
            chunkPos = this->getTilePosFromMouseClick(event.mouseButton.x, event.mouseButton.y);
            if (event.mouseButton.button == sf::Mouse::Left)
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_LEFT_CLICK, chunkPos.first, chunkPos.second));
            else if (event.mouseButton.button == sf::Mouse::Right)
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_RIGHT_CLICK, chunkPos.first, chunkPos.second));
        } else if (event.type == sf::Event::KeyPressed) {
            if (this->_eventMap.find(event.key.code) != this->_eventMap.end())
                eventQueue.push(arcade::Event(this->_eventMap.at(event.key.code)));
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
        return new arcade::SFML;
    }
}
