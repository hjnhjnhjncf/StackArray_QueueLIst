#include "queue.hpp"
#include "exceptions.hpp"

//Constructors, desturctor

template <class T>
QueueList<T>::~QueueList()
{
    data_.clear();
}

//Essentials
template <class T>
bool QueueList<T>::isEmpty()
{
    return data_.isEmpty();
}

template <class T>
void QueueList<T>::enQueue(const T& e)
{
    data_.addToBack(e);
    ++size_;
}

template <class T>
T QueueList<T>::deQueue()
{
    if(isEmpty())
       throw QueueUnderflow();  
    T value = data_.head();
    data_.removeHead();
    --size_;
    return value;
}

template <class T>
std::size_t QueueList<T>::size() const
{
    return size_;
}
