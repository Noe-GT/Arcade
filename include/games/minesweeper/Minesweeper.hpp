/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "games/AGame.hpp"

namespace arcade
{
    class Minesweeper : public AGame
    {
        class Tile
        {
            public:
                enum TileId
                {
                    N0, N1, N2, N3, N4, N5, N6, N7, N8, N9, BOMB
                };

                Tile(TileId id);
                ~Tile() = default;
                TileId getId() const;
                std::string getFilepath() const;
                std::string getHiddenFilepath() const;
                bool isRevealed() const;
                void resetId(TileId newId);

            private:
                void setFilepath();
                TileId _id;
                std::string _filepath;
                std::string _hiddenFilepath;
                bool _revealed;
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
            void compute(std::vector<Event> &eventQueue) final;
            std::unique_ptr<metadata::metadata_t> &getMetadatas();

        private:
            void setMetadatas();
            void initMap();
            std::vector<std::vector<Tile>> _map;
            GameStatus _status;
            bool _firstMove;
            std::unique_ptr<metadata::metadata_t> _metadatas;
    };
}

#endif /* !MINESWEEPER_HPP_ */
