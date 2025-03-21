/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Exception
*/

#include "global/Exception.hpp"

Exception::Exception(const std::string &exception) noexcept:
    _exception(exception)
{
}

Exception::~Exception() noexcept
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

ParametersException::~ParametersException() noexcept
{
}

LibraryLoadingException::LibraryLoadingException(const std::string &exception) noexcept:
    Exception(exception)
{
}

LibraryLoadingException::~LibraryLoadingException() noexcept
{
}
