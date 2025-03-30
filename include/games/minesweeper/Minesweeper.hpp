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
                std::pair<std::string, char> getTileDisplayInfos() const;
                bool isRevealed() const;
                void resetId(TileId newId);

            private:
                void setFilepath();
                TileId _id;
                bool _revealed;
                bool _flaged;
                std::pair<std::string, char> _tileDisplayInfos;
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
            std::unique_ptr<metadata::metadata_t> &getMetadata();

        private:
            Tile &getTile(size_t x, size_t y);
            size_t getNbBombsAround(size_t x, size_t y);
            void mapDisplay() const;
            std::optional<std::pair<size_t, size_t>> getTilePosFromMouseClick(const std::pair<int, int> &mousePos);
            std::pair<std::string, char> getHiddenDisplayInfos() const;
            std::pair<std::string, char> getFlagDisplayInfos() const;
            void setMetadata();
            void initMap();
            bool areCoordsInRange(size_t x, size_t y);
            void incAroundTile(size_t x, size_t y);
            void iterAround(size_t x, size_t y, std::function<void(size_t, size_t)> callback);
            void firstMoveManager(size_t x, size_t y);
            std::vector<std::vector<Tile>> _map;
            GameStatus _status;
            bool _firstMove;
            std::unique_ptr<metadata::metadata_t> _metadata;
            const size_t _nbBombs;
            size_t _bombsLeft;
            std::pair<std::string, char> _hiddenDisplayInfos;
            std::pair<std::string, char> _flagDisplayInfos;
    };
}

#endif /* !MINESWEEPER_HPP_ */
