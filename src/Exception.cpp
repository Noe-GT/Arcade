/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Exception
*/

#include "Exception.hpp"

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

DLLoaderException::DLLoaderException(const std::string &exception):
    Exception(exception)
{
}

DLLoaderException::~DLLoaderException()
{
}
