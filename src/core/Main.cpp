/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Main
*/

#include "core/Main.hpp"

int main(int ac, char **av)
{
    try {
        if (ac != 2)
            throw ParametersException("Binary must be launched with one parameter");
    } catch(const ParametersException &e) {
        std::cerr << e.what() << std::endl;
        return 84;
    }
    std::cout << av[1] << std::endl;
    return 0;
}
