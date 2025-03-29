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

class LibLister {
    public:
        LibLister();
        ~LibLister() = default;
        void display() const;

    private:
        std::vector<std::string> _gameLibs;
        std::vector<std::string> _graphicalLibs;
};

#endif /* !LIBLISTER_HPP_ */
