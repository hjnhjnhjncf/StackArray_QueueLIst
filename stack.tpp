#ifndef STACK_TPP
#define STACK_TPP
#include <exception>
#include "stack.hpp"
#include "exceptions.hpp"

//Constructors, assignment operators, destructor
template<class T>
StackArray<T>::StackArray(std::size_t size) :
    size_(size),
    top_(0)
{
    try
    {
        data_ = new T[size_ + 1];
    }
    catch(...)
    {
        throw WrongStackSize();
    }
}

template<class T>
StackArray<T>::StackArray(StackArray<T>&& src) :
    data_(src.data_),
    size_(src.size_),
    top_(src.top_)
{
    src.data_ = nullptr;
    src.size_ = 0;
    src.top_ = 0;
}

template<class T>
StackArray<T>::~StackArray()
{
    delete[] data_;
}

template<class T>
StackArray<T>& StackArray<T>::operator=(StackArray<T>&& src)
{
    if (this != &src)
    {
        delete[] data_;
        data_ = src.data_;
        size_ = src.size_;
        top_ = src.top_;
        src.data_ = nullptr;
        src.size_ = 0;
        src.top_ = 0;
    }
    return *this;
}

// Essentials

template<class T>
bool StackArray<T>::isEmpty() const
{
    return top_ == 0;
}

template<class T>
void StackArray<T>::push(const T& e)
{
    if (top_ == size_)
    {
        throw StackOverflow();
    }
    ++size_;
    data_[top_++] = e;
}

template<class T>
T StackArray<T>::pop()
{
    if(isEmpty())
    {
        throw StackUnderflow();
    }
    --size_;
    return data_[--top_];
}

template<class T>
const T StackArray<T>::top() const
{
    if (isEmpty())
    {
        throw StackUnderflow();
    }
    return data_[top_ - 1];
}

template <class T>
const std::size_t StackArray<T>::size() const
{
    return size_;
}
#endif //STACK_TPP
