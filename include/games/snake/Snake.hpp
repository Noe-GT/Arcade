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
#define DUP arcade::Snake::Direction::UP
#define DDOWN arcade::Snake::Direction::DOWN
#define DRIGHT arcade::Snake::Direction::RIGHT
#define DLEFT arcade::Snake::Direction::LEFT
#define MAPX 40
#define MAPY 30

namespace arcade
{
    class Snake : public arcade::AGame
    {
        public:
            enum class GameState {
                RUNNING,
                OVER,
                PAUSE
            };

            enum class Direction {
                UP,
                DOWN,
                RIGHT,
                LEFT
            };

            class SnakeTile
            {
                public:
                    SnakeTile(int x, int y, Direction direction);
                    SnakeTile(std::pair<int, int> pos, Direction direction);
                    ~SnakeTile() = default;

                    std::pair<int, int> _pos;
                    Direction _direction;
            };

            Snake();
            ~Snake() = default;
            void compute(std::queue<arcade::Event> &eventQueue) final;

        private:
            void move();
            void handleEvents(std::queue<arcade::Event> &eventQueue);
            void setTile(std::pair<int, int> pos, int label);
            void drawSnake();

            std::queue<SnakeTile> _snakeTiles;
            std::pair<int, int> _headPos;
            Direction _direction;
            int _snakeLen;
            std::chrono::steady_clock::time_point _startTime;
            std::chrono::steady_clock::time_point _timeRef;
            std::chrono::steady_clock::time_point _currentTime;
            arcade::Snake::GameState _gameState;
    };
};


// namespace arcade
// {
//     class Snake : public arcade::AGame
//     {
//         public:
//             enum class Direct {
//                 UP,
//                 DOWN,
//                 RIGHT,
//                 LEFT
//             };

//             class SnakeTile
//             {
//                 public:
//                     SnakeTile();
//                     // SnakeTile(int x, int y, Direct direction);
//                     ~SnakeTile() = default;

//                     std::pair<int, int> _headPos;
//                     Direct _direction;
//             };

//             Snake();
//             ~Snake() = default;
//             void compute(std::queue<arcade::Event> &eventQueue) final;
//             // void move();

//         // private:
//         //     std::queue<SnakeTile> _snakeTiles;
//         //     std::pair<int, int> _headPos;
//         //     Direction _direction;
//         //     int _snakeLen;
//         //     int _startTime;
//         //     int _clock;
//     };
// };

#endif /* !SNAKE_HPP_ */
