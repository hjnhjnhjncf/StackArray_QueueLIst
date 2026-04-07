#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP
#include <exception>
#include <string>

//StackOverflow
class StackOverflow : public std::exception
{
private:
    const char * reason_;

public:
    StackOverflow();
    const char * what() const noexcept; 
};

//StackUnderflow
class StackUnderflow : public std::exception
{
private:
    const char * reason_;

public:
    StackUnderflow();
    const char * what() const noexcept; 
};

//WrongStackSize
class WrongStackSize : public std::exception
{
private:
    const char * reason_;

public:
    WrongStackSize();
    const char * what() const noexcept;
};

//QueueOverflow
class QueueOverflow : public std::exception
{
private:
    const char * reason_;

public:
    QueueOverflow();
    const char * what() const noexcept;
};

//QueueUnderflow
class QueueUnderflow : public std::exception
{
private:
    const char * reason_;

public:
    QueueUnderflow();
    const char * what() const noexcept;
};
#endif
