#ifndef STACK_HPP
#define STACK_HPP
template <typename T>
class Stack
{
    public:
    virtual ~Stack() {}
    virtual void push(const T& e) = 0; // Adding an element
    virtual T pop() = 0; // Deleting an element
    virtual bool isEmpty() const = 0; // Check if empty
    virtual const T top() const = 0;
};

template <class T>
class StackArray : public Stack<T>
{
    private:
    T* data_;
    std::size_t size_;
    std::size_t top_;
    void swap(StackArray<T>& src);

    public:
    //Constructors, assignment operators, destructor
    StackArray(std::size_t size = 100); 
    StackArray(const StackArray<T>& src) = delete;
    StackArray(StackArray<T>&& src); 
    StackArray& operator=(const StackArray<T>& src) = delete;
    StackArray& operator=(StackArray&& src); 
    ~StackArray();

    //Essentials
    bool isEmpty() const override;
    void push(const T& e) override; 
    T pop() override; 
    const T top() const override;
    const std::size_t size() const;
};
#include "stack.tpp"
#endif //STACK_HPP
