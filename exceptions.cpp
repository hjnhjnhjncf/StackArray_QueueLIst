#include "exceptions.hpp"

//StackOverflow
StackOverflow::StackOverflow():
    reason_("Stack Overflow")
{}

const char * StackOverflow::what() const noexcept 
{ 
    return reason_; 
} 

//StackUnderflow
StackUnderflow::StackUnderflow():
    reason_("Stack Underflow")
{}

const char * StackUnderflow::what() const noexcept 
{
    return reason_; 
}

//WrongStackSize
WrongStackSize::WrongStackSize():
    reason_("WrongStackSize")
{}

const char * WrongStackSize::what() const noexcept
{ 
    return reason_; 
}

//QueueOverflow
QueueOverflow::QueueOverflow():
    reason_("QueueOverflow")
{}

const char * QueueOverflow::what() const noexcept
{
    return reason_;
}

//QueueUnderflow
QueueUnderflow::QueueUnderflow():
    reason_("QueueUnderflow")
{}

const char * QueueUnderflow::what() const noexcept
{
    return reason_;
}
