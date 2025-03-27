/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Metadata
*/

#ifndef METADATA_HPP_
#define METADATA_HPP_

#include <string>

typedef enum {
    GRAPHICAL,
    GAME
} LibType;

typedef struct metadata_s {
    std::string libName;
    std::string name;
    LibType type;
    size_t matrixX;
    size_t matrixY;
} metadata_t;

#endif /* !METADATA_HPP_ */
