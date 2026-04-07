#include <iostream>
#include <memory>
template <class T>
class Node
{
public:
                T data_;
                Node* next_;
                Node():
                        data_(),
                        next_(nullptr)
        {}
                Node(const T& value):
                        data_(value),
                        next_(nullptr)
        {}
                Node(T& value, Node* next):
                        data_(value),
                        next_(next)
        {}
                Node(T&& value):
                        data_(std::forward<T>(value)),
                        next_(nullptr)
        {}
};

template <class T>
class LinkedList
{
private:
                Node<T>* head_;
                Node<T>* tail_;
                std::size_t size_;
public:

        //Constr, destr

                LinkedList(): 
                        head_(nullptr), 
                        tail_(nullptr), 
                        size_(0)
        {}

                LinkedList(const T& value):
                        head_(new Node(value)),
                        tail_(head_),
                        size_(1)
        {}
                
                LinkedList(const LinkedList& other):
                        head_(nullptr),
                        tail_(nullptr),
                        size_(0)
        {
                if (other.head_ != nullptr)
                {
                std::size_t i{1};
                try
                {
                        head_ = new Node(other.head_->data_);
                        Node<T>* ptr = head_;
                        Node<T>* ptr2 = other.head_;
                        for (; i < other.size_; ++i)
                        {
                                ptr->next_ = new Node(ptr2->next_->data_);
                                ptr = ptr->next_;
                                ptr2 = ptr2->next_;
                        }
                tail_ = ptr;    
                size_ = other.size_;
                }
                catch   (...)
                {
                        Node<T>* ptr = head_;
                        while (ptr != nullptr)
                        {
                                Node<T>* temptr = ptr->next_;
                                delete ptr;
                                ptr = temptr;
                        }
                throw;
                }
                }
        }
                LinkedList(LinkedList&& other) noexcept:
                        head_(other.head_),
                        tail_(other.tail_),
                        size_(other.size_)
        {
                other.head_ = nullptr;
                other.tail_ = nullptr;
                other.size_ = 0;
        }
                
        ~LinkedList()
        {
                Node<T>* ptr = head_;
                for (std::size_t i{0}; i < size_; ++i)
                {
                        Node<T>* temptr = ptr->next_;
                        delete ptr;
                        ptr = temptr;
                }
        }

        // Operators

        LinkedList& operator=(const LinkedList& other)
        {
        if (this != &other)
        {
                std::size_t i{0};
                LinkedList<T> templist(other);
                swap(templist);
        }
        return *this;
        }

        LinkedList& operator=(LinkedList&& other)
        {
        if (this != &other)
        {
                std::size_t i{0};
                LinkedList<T> templist(std::move(other));
                swap(templist);
        }
        return *this;
        }

        Node<T>* operator[](std::size_t index)
        {
                Node<T>* ptr = head_;
                for (std::size_t i{0}; i < index; ++i)
                {
                        ptr = ptr->next_;
                }
                return ptr;
        }

        //QualityOfLife features

        const T tail() const
        {
                return tail_->data_;
        }

        const T head() const
        {
                return head_->data_;
        }

        const std::size_t size() const
        {
                return size_;
        }

        void out(std::ostream& o) const
        {
                Node<T>* temptr = head_;
                for (std::size_t i{0}; i < size(); ++i)
                {
                        o << temptr->data_ << '\n';
                        temptr = temptr->next_;
                }
        }
        
        bool isEmpty()
        {
                return (head_ == nullptr);
        }
        
        bool operator==(const LinkedList& other) const 
        {
            if (size_ != other.size_) 
                return false;
            Node<T>* temptr = head_;
            Node<T>* temptr1 = other.head_;
            while (temptr != nullptr && temptr1 != nullptr) 
            {
                if (temptr->data_ != temptr1->data_) 
                    return false;
                temptr = temptr->next_;
                temptr1 = temptr1->next_;
            }
            return temptr == nullptr && temptr1 == nullptr;
        }
        
        bool operator!=(const LinkedList& other) const
        {
            return !(*this == other);
        }

        //Data mng

        void removeHead()
        {
                if (head_ != nullptr)
                {
                        Node<T>* temptr = head_;
                        head_ = head_->next_;
                        delete temptr;
                        --size_;
                        if (size_ == 0)
                        tail_ = nullptr;
                }
        }

        void clear()
        {       if (head_ != nullptr)
                {
                        Node<T>* temptr = head_;
                        for (std::size_t i{0}; i<size_; ++i)
                        {
                                Node<T>* temptr2 = temptr;
                                temptr = temptr->next_;
                                delete temptr2;
                        }
                        head_=nullptr;
                        tail_=nullptr;
                        size_=0;
                }
        }

        
        void swap(LinkedList& other)
        {
                std::swap(head_, other.head_);
                std::swap(tail_, other.tail_);
                std::swap(size_, other.size_);
        }

        void addToBack(const T&value)
        {
            if (tail_ != nullptr)
            {
                Node<T>* temptr = tail_;
                tail_ = new Node(value);
                temptr->next_ = tail_;
                ++size_;
            }
            else
            {
                tail_ = new Node(value);
                head_ = tail_;
                ++size_;
            }
        }

        void addToFront(const T&value)
        {
            if (head_ != nullptr)
            {
                Node<T>* temptr = head_;
                head_ = new Node(value);
                head_ -> next_ = temptr;
                ++size_;
            }
            else
            {
                head_ = new Node(value);
                tail_ = head_;
                ++size_;
            }
        }
        
        void addToBack(T&&value)
        {
            if (tail_ != nullptr)
            {
                Node<T>* temptr = tail_;
                tail_ = new Node(std::move(value));
                temptr->next_ = tail_;
                ++size_;
            }
            else
            {
                tail_ = new Node(std::move(value));
                head_ = tail_;
                ++size_;
            }
        }

        void addToFront(T&&value)
        {
            if (head_ != nullptr)
            {
                Node<T>* temptr = head_;
                head_ = new Node(std::move(value));
                head_ -> next_ = temptr;
                ++size_;
            }
            else
            {
                head_ = new Node(std::move(value));
                tail_ = head_;
            }
        }

public:
        bool search(const T& value)
        {
            Node<T>* temptr = head_;
            if (temptr == nullptr) return false;
            if (temptr->data_ == value) return true;
            while (temptr->next_ != nullptr)
            {
                temptr = temptr->next_;
                if (temptr->data_ == value) return true;
            }
            return false;
        }       
private:
        Node<T>* searchNew(const T& value)
        {
            Node<T>* temptr = head_;
            while (temptr->next_ != nullptr && temptr->next_->data_ <= value)
            {
                temptr = temptr->next_;
            }
            return temptr;
        }

public:
        void insert(const T& value)
        {
        if (isEmpty()) 
        {
            head_ = new Node(value);
            tail_ = head_;
            size_ = 1;
            return;
        }
                if (tail() < value)
                        addToBack(value);
                else if (head() > value)
                        addToFront(value);
                else
                {
                    Node<T>* temptr = searchNew(value);
                    Node<T>* temptr2 = new Node(value);
                    temptr2->next_ = temptr->next_;
                    temptr->next_ = temptr2;
                    ++size_;
            if(temptr == tail_)
                tail_ = temptr2;
                }
        }
    
    void insert(T&& value)
        {
        if (isEmpty()) 
        {
            head_ = new Node(std::move(value));
            tail_ = head_;
            size_ = 1;
            return;
        }
                if (tail() < value)
                        addToBack(std::move(value));
                else if (head() > value)
                        addToFront(std::move(value));
                else
                {
            Node<T>* temptr = searchNew(value);
            Node<T>* temptr2 = new Node(std::move(value));
            temptr2->next_ = temptr->next_;
            temptr->next_ = temptr2;
            ++size_;
            if(temptr == tail_)
                tail_ = temptr2;
                }
        }
        
private:
    void insert(Node<T>* node, Node<T>* where)
        {
                if (tail() <= node->data_)
                {
                        tail_->next_ = node;
                        tail_ = node;
                        ++size_;
                }
                else if (head() >= node->data_)
                {
                        node->next_ = head_;
                        head_ = node;
                        ++size_;
                }
                else
                {
                node->next_ = where->next_;
                where->next_ = node;
                ++size_;
                }
        }

        //Weird and specific
public:
        void removeKey(const T& key)
        {
            if (head_ == nullptr)
                return;
            Node<T>* temptr = head_;
            Node<T>* temptr4 = nullptr;
            while(temptr->data_ < key && temptr->next_ != nullptr)
            {
                temptr4 = temptr;
                temptr = temptr->next_;
            }
            if (temptr == nullptr || temptr->data_ != key)
                    return;
            Node<T>* temptr2 = temptr;
            while(temptr2 != nullptr && temptr2->data_ == key)
            {
                Node<T>* temptr3 = temptr2;
                temptr2 = temptr2->next_;
                delete temptr3;
                --size_;
            }
            if (temptr4 == nullptr)
                head_ = temptr2;
            else
                temptr4->next_ = temptr2;    
            if (temptr2 == nullptr)
                tail_ = temptr4;
            if (size_ == 0) 
            {
                head_ = nullptr;
                tail_ = nullptr;
            }
        }
 
        LinkedList getListUniqueKeys() const
        {
                LinkedList<T> result;
                if (head_ == nullptr)
                    return result;
                Node<T>* temptr = head_;
                result.insert(temptr->data_);
                temptr = temptr->next_;
                while (temptr != nullptr)
                {
                    if (temptr->data_ != result.tail())
                        result.insert(temptr->data_);
                    temptr = temptr->next_;
                }
                return result;
        }       

        std::size_t getNumberUniqueKeys()
        {
                LinkedList<T> temp = getListUniqueKeys();
                return temp.size();
        }

    
        void merge(LinkedList&& other) 
        {
        if (other.head_ == nullptr)
            return;
        if (head_ == nullptr) 
        {
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
            return;
        }
        Node<T>* temptr = head_;
        Node<T>* temptr1 = other.head_;
        Node<T>* temptr2 = nullptr;
        std::size_t insert{0};
        while (temptr1 != nullptr) 
        {
            if (temptr == nullptr) 
            {
                temptr2->next_ = temptr1;
                tail_ = other.tail_;
                size_ += (other.size_ - insert);
                break;
            }
            if (temptr1->data_ < temptr->data_) 
            {
                Node<T>* nextOther = temptr1->next_;
                temptr1->next_ = temptr;
                if (temptr2 == nullptr) 
                {
                    head_ = temptr1;
                } 
                else 
                {
                    temptr2->next_ = temptr1;
                }
                temptr2 = temptr1;
                temptr1 = nextOther;
                ++size_;
                ++insert;
            } 
            else 
            {
                temptr2 = temptr;
                temptr = temptr->next_;
            }
        }
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
        }       
};
