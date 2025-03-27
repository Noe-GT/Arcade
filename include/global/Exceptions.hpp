/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Exceptions
*/

#ifndef EXCEPTIONS_HPP_
#define EXCEPTIONS_HPP_

#include <exception>
#include <string>

class Exception : public std::exception
{
    public:
        Exception(const std::string &exception) noexcept;
        ~Exception() noexcept = default;
        const char *what() const noexcept final;

    private:
        std::string _exception;
};

class ParametersException: public Exception
{
    public:
        ParametersException(const std::string &exception) noexcept;
        ~ParametersException() noexcept = default;
};

class LibraryLoadingException: public Exception
{
    public:
        LibraryLoadingException(const std::string &exception) noexcept;
        ~LibraryLoadingException() noexcept = default;
};

class PathFindingException: public Exception
{
    public:
        PathFindingException(const std::string &exception) noexcept;
        ~PathFindingException() noexcept = default;
};

class LoadingException: public Exception
{
    public:
        LoadingException(const std::string &exception) noexcept;
        ~LoadingException() noexcept = default;
};

class OutOfRangeException: public Exception
{
    public:
        OutOfRangeException(const std::string &exception) noexcept;
        ~OutOfRangeException() noexcept = default;
};

#endif /* !EXCEPTIONS_HPP_ */
