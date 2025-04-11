/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include "games/AGame.hpp"
#include "core/LibLister.hpp"
#include "global/ScoreManager.hpp"

#define AM arcade::Menu
#define MAPX 40
#define MAPY 30
#define ASSETS_PATH "assets/games/menu/"
#define MAX_PLAYER_NAME_LENGTH 20

namespace arcade
{
    class Menu : public arcade::AGame
    {
        public:
            enum Chunk {
                EMPTY,
                EDGE
            };

            Menu();
            ~Menu() = default;
            void compute(std::queue<arcade::Event> &eventQueue) final;

            static const std::unordered_map<arcade::Event::Type, char> _eventCharMap;

        private:
            void init_mapReferences(arcade::Data &data);
            void addReference(int label, std::string path, char symbol, Data &data);
            void handleTexts();
            void handleEvents(std::queue<arcade::Event> &eventQueue);
            void setLibsNames();
            void runGame();
            void eventSwitch(Event &event);
            void handlePlayerName(arcade::Event &eventQueue);
            void handleLeadeboard();

            size_t _selectedGraphic;
            size_t _selectedGame;
            std::string _playerName;
            std::vector<std::string> _gameLibs;
            std::vector<std::string> _graphicLibs;
    };
};

#endif /* !MENU_HPP_ */
