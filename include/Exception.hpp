/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Exception
*/

#ifndef EXCEPTION_HPP_
#define EXCEPTION_HPP_

#include <exception>
#include <string>

class Exception : public std::exception
{
    public:
        Exception(const std::string &exception) noexcept;
        ~Exception() noexcept;
        const char *what() const noexcept final;

    private:
        std::string _exception;
};

class DLLoaderException : public Exception
{
    public:
        DLLoaderException(const std::string &exception) noexcept;
        ~DLLoaderException() noexcept;
};

#endif /* !EXCEPTION_HPP_ */
