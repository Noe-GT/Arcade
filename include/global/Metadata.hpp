/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Metadata
*/

#ifndef METADATA_HPP_
#define METADATA_HPP_

#include <string>

namespace arcade
{
    namespace metadata
    {
        typedef enum {
            GRAPHICAL,
            GAME
        } LibType;

        typedef struct {
            std::string libName;
            std::string name;
            LibType type;
            size_t matrixWidth;
            size_t matrixHeight;
        } metadata_t;
    }
}

#endif /* !METADATA_HPP_ */
