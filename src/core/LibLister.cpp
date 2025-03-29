/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** LibLister
*/

#include "core/LibLister.hpp"

LibLister::LibLister()
{
    DIR *dir = opendir("lib");
    struct dirent *dirent;
    std::vector<std::string> libs;
    std::string tmp;
    std::unique_ptr<arcade::metadata::metadata_t> metadata;

    if (!dir)
        throw PathFindingException("Can't find 'lib' directory");
    dirent = readdir(dir);
    while (dirent) {
        tmp = dirent->d_name;
        if (!(tmp[0] == '.' || tmp.size() < 11 || tmp.substr(tmp.size() - 3) != ".so"))
            libs.push_back(dirent->d_name);
        dirent = readdir(dir);
    }
    closedir(dir);
    for (size_t i = 0; i < libs.size(); i++) {
        arcade::DLLoader loader(libs[i]);
        metadata.reset(loader.getInstance<arcade::metadata::metadata_t>("getLibMetadata"));
        if (metadata->type == arcade::metadata::GRAPHICAL)
            this->_graphicalLibs.push_back(libs[i]);
        else if (metadata->type == arcade::metadata::GAME)
            this->_gameLibs.push_back(libs[i]);
        else
            throw LibraryLoadingException("Unknown library type");
    }
}

void LibLister::display() const
{
    std::cout << "Graphical libraries :" << std::endl;
    for (size_t i = 0; i < this->_graphicalLibs.size(); i++)
        std::cout << this->_graphicalLibs[i] << std::endl;

    std::cout << std::endl;

    std::cout << "Game libraries :" << std::endl;
    for (size_t i = 0; i < this->_gameLibs.size(); i++)
        std::cout << this->_gameLibs[i] << std::endl;
}
