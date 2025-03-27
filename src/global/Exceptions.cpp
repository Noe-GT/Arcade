/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Exceptions
*/

#include "global/Exceptions.hpp"

Exception::Exception(const std::string &exception) noexcept:
    _exception(exception)
{
}

const char *Exception::what() const noexcept
{
    return this->_exception.c_str();
}

ParametersException::ParametersException(const std::string &exception) noexcept:
    Exception(exception)
{
}

LibraryLoadingException::LibraryLoadingException(const std::string &exception) noexcept:
    Exception(exception)
{
}

PathFindingException::PathFindingException(const std::string &exception) noexcept:
    Exception(exception)
{
}

LoadingException::LoadingException(const std::string &exception) noexcept:
    Exception(exception)
{
}

OutOfRangeException::OutOfRangeException(const std::string &exception) noexcept:
    Exception(exception)
{
}
