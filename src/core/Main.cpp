/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Main
*/

#include "core/Core.hpp"

int main(int ac, char **av)
{
    (void)ac;
    (void)av;
    LibLister lister;

    lister.display();
    // try {
    //     if (ac != 2)
    //         throw ParametersException("Binary must be launched with one parameter");
    // } catch (const ParametersException &e) {
    //     std::cerr << e.what() << std::endl;
    //     return 84;
    // }
    // try {
    //     arcade::Core core(av[1]);
    //     arcade::Data data;
    //     core.getGraphical()->display(data); // valgrind errors here !!!
    // } catch (const LibraryLoadingException &e) {
    //     std::cerr << e.what() << std::endl;
    //     return 84;
    // }
    // std::cout << "OK" << std::endl;
    return 0;
}
