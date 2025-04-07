/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** LibLister
*/

#include "core/LibLister.hpp"

arcade::LibLister::LibLister() :
_libDirectory(LIB_DIRECTORY)
{
    DIR *dir = opendir(LIB_DIRECTORY);
    struct dirent *dirent;
    std::vector<std::string> libs;
    std::string tmp;
    std::unique_ptr<bool> libGame;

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
        arcade::DLLoader loader(this->_libDirectory + libs[i]);
        libGame.reset(loader.getInstance<bool>("isGame"));
        if (libGame && !*libGame)
            this->_graphicalLibs.push_back(libs[i]);
        else if (libGame && *libGame)
            this->_gameLibs.push_back(libs[i]);
        else
            throw LibraryLoadingException("Unknown library type");
    }
}

void arcade::LibLister::display() const
{
    std::cout << "Graphical libraries :" << std::endl;
    for (size_t i = 0; i < this->_graphicalLibs.size(); i++)
        std::cout << this->_graphicalLibs[i] << std::endl;

    std::cout << std::endl;

    std::cout << "Game libraries :" << std::endl;
    for (size_t i = 0; i < this->_gameLibs.size(); i++)
        std::cout << this->_gameLibs[i] << std::endl;
}

std::vector<std::string> &arcade::LibLister::getGameLibs()
{
    return this->_gameLibs;
}

std::vector<std::string> &arcade::LibLister::getGraphicalLibs()
{
    return this->_graphicalLibs;
}

std::string arcade::LibLister::getLibDirectory() const
{
    return this->_libDirectory;
}

bool arcade::LibLister::isGameLib(const std::string &path) const
{
    for (std::string libName : this->_gameLibs)
        if (libName == path || this->_libDirectory + libName == path)
            return true;
    return false;
}

bool arcade::LibLister::isGraphicalLib(const std::string &path) const
{
    for (std::string libName : this->_graphicalLibs) {
        if (libName == path || this->_libDirectory + libName == path) {
            return true;
        }
    }
    return false;
}

int arcade::LibLister::getIndexGame(const std::string &path) const
{
    int index = 0;

    for (std::string libName : this->_gameLibs) {
        if (libName == path || this->_libDirectory + libName == path) {
            return index;
        }
        index++;
    }
    return -1;
}

int arcade::LibLister::getIndexGraphical(const std::string &path) const
{
    int index = 0;

    for (std::string libName : this->_graphicalLibs) {
        if (libName == path || this->_libDirectory + libName == path) {
            return index;
        }
        index++;
    }
    return -1;
}
