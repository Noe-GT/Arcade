/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include "games/minesweeper/Minesweeper.hpp"

arcade::Minesweeper::Minesweeper()
{
}

void arcade::Minesweeper::compute(std::vector<Event> &eventQueue)
{
    (void)eventQueue;
}

extern "C"
{
    arcade::metadata::metadata_t *getMetadatas()
    {
        arcade::metadata::metadata_t *md = new arcade::metadata::metadata_t;

        md->libName = "arcade_minesweeper.so";
        md->name = "MineSweeper";
        md->type = arcade::metadata::GAME;
        md->matrixX = 20;
        md->matrixY = 15;
        return md;
    }

    arcade::IGame *arcadeEntryPoint()
    {
        return new arcade::Minesweeper;
    }
}
