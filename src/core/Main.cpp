/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Main
*/

#include "core/Core.hpp"
#include "global/ScoreManager.hpp"

int main(int ac, char **av)
{
    // if (ac != 2) {
    //     std::cerr << "Binary must be launched with one parameter" << std::endl;
    //     return 84;
    // }
    // try {
    //     arcade::Core core(av[1]);
    //     core.run();
    // } catch (const LibraryLoadingException &e) {
    //     std::cerr << e.what() << std::endl;
    //     return 84;
    // }
    (void)ac;
    (void)av;
    ScoreManager sm;

    sm.setNewScore("couscous", "ZAZA", 1);
    sm.display();
    return 0;
}
