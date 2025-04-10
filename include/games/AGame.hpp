/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** AGame
*/

#ifndef AGAME_HPP_
#define AGAME_HPP_

#include "games/IGame.hpp"
#include "global/ScoreManager.hpp"

namespace arcade
{
    class AGame : public arcade::IGame
    {
        public:
            AGame();
            ~AGame() = default;
            virtual void compute(std::queue<arcade::Event> &eventQueue) = 0;
            Data &getData() final;
            bool setHighScore(const std::string &gameName, const std::string &username, long score);

        protected:
            enum HighScoreState
            {
                FALSE,
                TRUE,
                UNDEFINED
            };
            HighScoreState _highScore;
            Data _data;
    };
};
#endif /* !AGAME_HPP_ */
