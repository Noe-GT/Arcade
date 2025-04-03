/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#ifndef SNAKE_HPP_
#define SNAKE_HPP_

#include "games/AGame.hpp"

#include <chrono>
#include <random>
#define DUP arcade::Snake::Direction::UP
#define DDOWN arcade::Snake::Direction::DOWN
#define DRIGHT arcade::Snake::Direction::RIGHT
#define DLEFT arcade::Snake::Direction::LEFT
#define AS arcade::Snake
#define INITIAL_STATE arcade::Snake::GameState::START
#define MAPX 40
#define MAPY 30
#define BASE_SNAKE_LEN 4
#define BASE_SPEED 100 // time in miliseconds between movements (low is fast)
#define ASSETS_PATH "assets/games/snake/"

namespace arcade
{
    class Snake : public arcade::AGame
    {
        public:
            enum GameState {
                START,
                RUNNING,
                OVER,
                PAUSE
            };

            enum Direction {
                UP,
                DOWN,
                RIGHT,
                LEFT
            };

            enum Chunk {
                EMPTY,
                FOOD,
                HEAD_UP,
                HEAD_DOWN,
                HEAD_RIGHT,
                HEAD_LEFT,
                TAIL_UP,
                TAIL_DOWN,
                TAIL_RIGHT,
                TAIL_LEFT,
                BODY_VERTICAL,
                BODY_HORIZONTAL,
                BODY_TOPRIGHT,
                BODY_BOTTOMRIGHT,
                BODY_TOPLEFT,
                BODY_BOTTOMLEFT
            };

            class SnakeTile
            {
                public:
                    SnakeTile(int x, int y, AS::Direction direction);
                    SnakeTile(std::pair<int, int> pos, AS::Direction direction);
                    ~SnakeTile() = default;

                    std::pair<int, int> _pos;
                    Direction _direction;
            };

            class Food
            {
                public:
                    Food();
                    Food(Data &data);
                    Food(Data &data, int x, int y);
                    ~Food() = default;
                private:
                    std::pair<int,int> _pos;
            };

            Snake();
            ~Snake() = default;
            void compute(std::queue<arcade::Event> &eventQueue) final;
            std::unique_ptr<metadata::metadata_t> &getMetadata();

        private:
            void reset();
            void init_mapReferences(arcade::Data &data);
            void addReference(int label, std::string path, char symbol, Data &data);
            void setMetadata();
            void move();
            void handleTexts();
            bool colision(std::pair<int, int> pos);
            void directionSwitch(std::pair<int, int> &pos, arcade::Snake::Direction direct);
            void handleEvents(std::queue<arcade::Event> &eventQueue);
            void eventSwitch(Event &event);
            void setMapTile(std::pair<int, int> pos, AS::Chunk label);
            void drawSnake();
            void drawSnakeHead(int i);
            void drawSnakeTail(int i);
            void drawSnakeBody(int i);
            void eat();
            int getMapTile(std::pair<int, int> pos);
            std::pair<int, int> elongateSnakeX(arcade::Snake::Direction direct, std::pair<int, int> pos);
            std::pair<int, int> elongateSnakeY(arcade::Snake::Direction direct, std::pair<int, int> pos);

            arcade::Snake::GameState _gameState;
            std::chrono::steady_clock::time_point _startTime;
            std::chrono::steady_clock::time_point _timeRef;
            std::chrono::steady_clock::time_point _currentTime;
            int _snakeLen;
            Direction _direction;
            std::deque<SnakeTile> _snakeTiles;
            arcade::Snake::Food _food;
            std::unique_ptr<metadata::metadata_t> _metadata;
    };
};

#endif /* !SNAKE_HPP_ */
