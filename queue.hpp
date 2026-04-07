#ifndef QUEUE_HPP
#define QUEUE_HPP
#include <cstddef>
#include "node.hpp"
template <class T>
class Queue
{
public:
virtual ~Queue() {}
virtual void enQueue(const T& e) = 0; // Element addition
virtual T deQueue() = 0; // Element deletion
virtual bool isEmpty() = 0; // Emptyness check
};

template <class T>
class QueueList : public Queue<T>
{
        LinkedList<T> data_;
        std::size_t size_ = 0;

    public:

        //Constructors, destructor
        QueueList() = default;
        ~QueueList() override;

        //Essentials
        bool isEmpty() override;
        void enQueue(const T& e) override;
        T deQueue() override;
        std::size_t size() const;
};
#include "queue.tpp"
#endif
