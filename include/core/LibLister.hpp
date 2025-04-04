/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** LibLister
*/

#ifndef LIBLISTER_HPP_
#define LIBLISTER_HPP_

#include <vector>
#include <string>
#include <memory>
#include <dirent.h>
#include "global/Exceptions.hpp"
#include "core/DLLoader.hpp"
#include <iostream>
#include "global/Metadata.hpp"

#define AL arcade::LibLister*
#define LIB_DIRECTORY "lib/"

namespace arcade {
    class LibLister {
        public:
            LibLister();
            ~LibLister() = default;
            void display() const;
            std::vector<std::string> &getGameLibs();
            std::vector<std::string> &getGraphicalLibs();
            std::string getLibDirectory() const;
            bool isGameLib(const std::string &path) const;
            bool isGraphicalLib(const std::string &path) const;
            int getIndexGame(const std::string &path) const;
            int getIndexGraphical(const std::string &path) const;

        private:
            const std::string _libDirectory;
            std::vector<std::string> _gameLibs;
            std::vector<std::string> _graphicalLibs;
    };
};

#endif /* !LIBLISTER_HPP_ */
