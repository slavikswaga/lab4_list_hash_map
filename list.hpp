#pragma once
#include <iostream>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <type_traits>

template <typename T> class DoubleLinkedListIterator;
template <typename T> class ConstDoubleLinkedListIterator;

template <typename T>
struct TemplateNode
{
    std::shared_ptr<TemplateNode> next;
    std::weak_ptr<TemplateNode> prev;
    T data;
};

template <typename T>
class DoubleLinkedList
{
    using node = TemplateNode<T>;
    private:
    std::shared_ptr<node> head = std::make_shared<node>();
    std::shared_ptr<node> tail = std::make_shared<node>();
    size_t size_;
    public:
    explicit DoubleLinkedList(){
        head->next = tail;
        tail->prev = head;
        size_ = 0;
    }
    explicit DoubleLinkedList(size_t N) : DoubleLinkedList() {
        auto last_node = head;
        for(size_t i = 0; i < N; ++i)
        {
            auto curr_node = std::make_shared<node>(); // create node and shared_ptr to node
            curr_node->prev = last_node;
            last_node->next = curr_node;

            last_node = curr_node;
            ++size_;
        }
        last_node->next = tail;
        tail->prev = last_node;
    }
    ~DoubleLinkedList(){}

    DoubleLinkedList(DoubleLinkedList&& other):
        head(std::move(other.head)),
        tail(std::move(other.tail)),
        size_(other.size_)
    {
        other.clear();
    }

    DoubleLinkedList& operator=(DoubleLinkedList&& other){
        if(this != &other){
            DoubleLinkedList temp(std::move(other));
            temp.swap(*this);
        }
        return *this;
    }

    DoubleLinkedList(const DoubleLinkedList& other) : DoubleLinkedList(){
        DoubleLinkedList temp(other.size_);
        auto temp_it = temp.begin();
        for(auto it = other.cbegin();
            it != other.cend();
            ++it, ++temp_it){
                *temp_it = *it; //copy data
            }
        temp.swap(*this);
    }

    DoubleLinkedList& operator=(const DoubleLinkedList& other){
        if(this != &other){
            DoubleLinkedList temp(other);
            temp.swap(*this);
        }
        return *this;
    }

    void swap(DoubleLinkedList& other) noexcept{
        std::swap(this->head, other.head);
        std::swap(this->tail, other.tail);
        std::swap(this->size_, other.size_);
    }

    size_t size() const{
        return size_;
    };

    bool empty() const{
        return size_ == 0;
    }

    void push_front(const T& value){
        auto second_node = head->next;
        auto first_node = std::make_shared<node>();
        first_node->data = value;

        head->next = first_node; 
        first_node->next = second_node;
        first_node->prev = head;
        second_node->prev = first_node;

        ++size_;
    }

    void push_back(const T& value){
        auto second_last_node = tail->prev.lock();
        auto first_last_node = std::make_shared<node>();
        first_last_node->data = value;

        tail->prev = first_last_node; 
        first_last_node->next = tail;
        first_last_node->prev = second_last_node;
        second_last_node->next = first_last_node;

        ++size_;
    }

    void pop_front(){
        if(!empty()){
            auto second_node = head->next->next;
            head->next = second_node;

            second_node->prev = head;
            --size_;
        }
        
    }

    void pop_back(){
        if(!empty()){
            auto last_second_node = tail->prev.lock()->prev.lock();
            tail->prev = last_second_node;

            last_second_node->next = tail;
            --size_;
        }
    }
   
    T getAt(size_t index) const{
        if(index >= size_) throw std::out_of_range("list index out of range");
        size_t n = 0;
        node* ptr = head->next.get();
        while(n != index){
            ptr = ptr->next.get();
            ++n;
        }
        return ptr->data;
    }
    T operator[](size_t index) const{
        return getAt(index);
    }

    std::shared_ptr<node> get_pointer_node(size_t index) const{
        if(index >= size_) throw std::out_of_range("list index out of range");
        size_t n = 0;
        std::shared_ptr<node> ptr = head->next;
        while(n != index){
            ptr = ptr->next;
            ++n;
        }
        return ptr;
    }

    void insert(size_t pos, const T& value){
        if(pos == size_){
            push_back(value);
            return;
        }
        if(pos == 0){
            push_front(value);
            return;
        }
        std::shared_ptr<node> right = get_pointer_node(pos);
        std::shared_ptr<node> left = right->prev.lock();

        auto new_node = std::make_shared<node>();
        new_node->data = value;

        new_node->prev = left;
        new_node->next = right;
        right->prev = new_node;
        left->next = new_node;
        ++size_;
    }

    void erase(size_t pos){
        std::shared_ptr<node> to_delete = get_pointer_node(pos);
        std::shared_ptr<node> left = to_delete->prev.lock();
        std::shared_ptr<node> right = to_delete->next;

        left->next = right;
        right->prev = left;
        --size_;
    }

    void clear(){
        if (!head || !tail) {
            head = std::make_shared<node>();
            tail = std::make_shared<node>();
        }
        head->next = tail;
        tail->prev = head;
        size_ = 0;
    }

    const T& front() const{
        if(empty())
            throw std::out_of_range("List is empty");
        return head->next->data;
    }

    const T& back() const{
        if(empty())
            throw std::out_of_range("List is empty");
        return (tail->prev.lock())->data;
    }
    T& front(){
        if(empty())
            throw std::out_of_range("List is empty");
        return head->next->data;
    }

    T& back(){
        if(empty())
            throw std::out_of_range("List is empty");
        return (tail->prev.lock())->data;
    }

    using iterator = DoubleLinkedListIterator<T>;
    using const_iterator = ConstDoubleLinkedListIterator<T>;
    iterator begin() {
        return iterator(head->next.get());
    }
    iterator end() {
        return iterator(tail.get());
    }
    const_iterator cbegin() const{
        return const_iterator(head->next.get());
    }
    const_iterator cend() const{
        return const_iterator(tail.get());
    }

};

template <typename T>
class DoubleLinkedListIterator
{
    using node = TemplateNode<T>;
    private:
    node* ptr_;
    public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;
    using iterator_category =
    std::bidirectional_iterator_tag;

    friend class ConstDoubleLinkedListIterator<T>;

    DoubleLinkedListIterator() : ptr_(nullptr) {}
    explicit DoubleLinkedListIterator(node* ptr) :
        ptr_(ptr) {}

    DoubleLinkedListIterator& operator++(){
        ptr_ = ptr_->next.get();
        return *this;
    }
    DoubleLinkedListIterator& operator--(){
        ptr_ = ptr_->prev.lock().get();
        return *this;
    }

    reference operator*() const{
        return (*ptr_).data;
    }
    pointer operator->() const{
        return &(ptr_->data);
    }
    bool operator!=(const DoubleLinkedListIterator& other) const{
        return (*this).ptr_ != other.ptr_;
    }

    bool operator==(const DoubleLinkedListIterator& other) const{
        return (*this).ptr_ == other.ptr_;
    }
};

template <typename T>
class ConstDoubleLinkedListIterator
{
    using node = TemplateNode<T>;
    private:
    const node* ptr_;
    public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;
    using iterator_category =
    std::bidirectional_iterator_tag;

    friend class DoubleLinkedListIterator<T>;
    ConstDoubleLinkedListIterator() : ptr_(nullptr) {}
    explicit ConstDoubleLinkedListIterator(const node* ptr) :
        ptr_(ptr) {}

    ConstDoubleLinkedListIterator& operator++(){
        ptr_ = ptr_->next.get();
        return *this;
    }

    ConstDoubleLinkedListIterator operator++(int){
        ConstDoubleLinkedListIterator it = *this;
        ptr_ = ptr_->next.get();
        return it;
    }
    ConstDoubleLinkedListIterator& operator--(){
        ptr_ = ptr_->prev.lock().get();
        return *this;
    }
    ConstDoubleLinkedListIterator operator--(int){
        ConstDoubleLinkedListIterator it = *this;
        ptr_ = ptr_->prev.lock().get();
        return it;
    }

    reference operator*() const{
        return (*ptr_).data;
    }
    pointer operator->() const{
        return ptr_.data;
    }
    bool operator!=(const ConstDoubleLinkedListIterator& other) const{
        return (*this).ptr_ != other.ptr_;
    }

    bool operator==(const ConstDoubleLinkedListIterator& other) const{
        return (*this).ptr_ == other.ptr_;
    }
};