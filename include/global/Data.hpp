/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Data
*/

#ifndef DATA_HPP_
#define DATA_HPP_

#include "global/Event.hpp"
#include <queue>
#include <map>
#include <string>
#include "global/Exceptions.hpp"

namespace arcade {
    class Text
    {
        public:
            Text(std::string content, int x, int y, int size);
            ~Text() = default;
            std::string getContent() const;
            std::pair<int, int> getPosition() const;
            int getSize() const;

        private:
            std::string _content;
            std::pair<int, int> _pos;
            int _size;
    };

    class Data
    {
        public:
            Data();
            ~Data() = default;
            std::vector<std::vector<int>> getGameMap() const;
            std::map<int, std::pair<std::string, char>> getMapReferences() const;
            std::pair<std::string, char> getReference(int label) const;
            std::vector<Text> getTexts() const;

            void setGameMap(std::vector<std::vector<int>> newMap);
            void setGameMapCell(int x, int y, int value);
            void setMapReferences(std::map<int, std::pair<std::string, char>> NewMapReferences);
            void setTexts(std::vector<Text> newTexts);
            void addText(Text newText);

        private:
            std::vector<std::vector<int>> _gameMap;
            std::map<int, std::pair<std::string, char>> _mapReferences;
            std::vector<Text> _texts;
    };
};

#endif /* !DATA_HPP_ */
