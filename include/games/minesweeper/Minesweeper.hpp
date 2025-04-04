/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "games/AGame.hpp"
#include "global/RandGen.hpp"
#include <iostream>
#include <optional>
#include "global/Utils.hpp"
#include <functional>
#include <chrono>

#define TIME_LIMIT_SECONDS 180

namespace arcade
{
    class Minesweeper : public AGame
    {
        class Tile
        {
            public:
                enum TileId
                {
                    N0, N1, N2, N3, N4, N5, N6, N7, N8, BOMB
                };

                Tile(TileId id);
                ~Tile() = default;
                TileId getId() const;
                bool isRevealed() const;
                void reveal();
                bool isFlaged() const;
                void flag(bool status);
                void resetId(TileId newId);

            private:
                TileId _id;
                bool _revealed;
                bool _flaged;
        };

        public:
            enum GameStatus
            {
                PLAYING,
                WIN,
                LOSE
            };

            Minesweeper();
            ~Minesweeper() = default;
            void compute(std::queue<Event> &eventQueue) final;

        private:
            void setGame();
            Tile &getTile(size_t x, size_t y);
            void mapDisplay();
            std::optional<std::pair<size_t, size_t>> getTilePosFromMouseClick(const std::pair<int, int> &mousePos);
            void initData();
            void initMap();
            void refreshMapData(size_t x, size_t y);
            void mine(std::pair<int, int> mousePos);
            void flag(std::pair<int, int> mousePos);
            bool areCoordsInRange(size_t x, size_t y);
            void iterAround(size_t x, size_t y, void (Minesweeper::*callback)(size_t, size_t));
            void firstMoveManager(size_t x, size_t y);
            bool isGameWon();
            void revealMines();
            void inputManager(Event &evt);
            void setTexts();
            void incrTile(size_t x, size_t y);
            void revealTile(size_t x, size_t y);
            void revealTileIfZero(size_t x, size_t y);
            const size_t _matrixWidth;
            const size_t _matrixHeight;
            const size_t _nbBombs;
            size_t _bombsLeft;
            size_t _score;
            std::chrono::_V2::system_clock::time_point _timer;
            int64_t _elapsedTime;
            GameStatus _status;
            bool _firstMove;
            std::vector<std::vector<Tile>> _map;
    };
}

#endif /* !MINESWEEPER_HPP_ */
