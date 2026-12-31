#ifndef LINKED_LIST_H_INCLUDED
#define LINKED_LIST_H_INCLUDED
#include <cstddef>
#include <stdexcept>
#include <initializer_list>
#include <utility>
template<typename T>
class linked_list{
private:
    struct node{
        T val;
        node *prev;
        node *next;
        node(const T&v):val(v),prev(nullptr),next(nullptr){}
    };
    node *head = nullptr, *tail = nullptr;
    size_t list_size = 0;
    node* get_add(size_t index) const{
        if(index >= list_size){
            return nullptr;
        }
        node* p;
        if(index <= list_size / 2){
            p = head;
            for(size_t i = 0; i < index; ++i){
                p = p->next;
            }
        }else{
            p = tail;
            for(size_t i = list_size - 1; i > index; --i){
                p = p->prev;
            }
        }
        return p;
    }
    void copy_from(const linked_list& other){
        clear();
        node* p = other.head;
        while(p != nullptr){
            push_back(p->val);
            p = p->next;
        }
    }
    void push_back(const T& dat){
        node* newNode = new node(dat);
        if(list_size == 0){
            head = newNode;
            tail = newNode;
        }else{
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        list_size++;
    }
public:
    linked_list() = default;
    linked_list(std::initializer_list<T> il){
        for(const auto& v : il){
            push_back(v);
        }
    }
    linked_list(const linked_list& other){
        copy_from(other);
    }
    linked_list& operator=(const linked_list& other){
        if(this == &other) return *this;
        copy_from(other);
        return *this;
    }
    ~linked_list(){
        clear();
    }
    T get_value(size_t index) const{
        if(index >= list_size){
            throw std::out_of_range("index out of range");
        }
        node* p = get_add(index);
        return p->val;
    }
    void insert(size_t pos, const T& dat){
        if(pos > list_size){
            throw std::out_of_range("pos out of range");
        }
        node* newNode = new node(dat);
        if(list_size == 0){
            head = newNode;
            tail = newNode;
            list_size++;
            return;
        }
        if(pos == 0){
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }else if(pos == list_size){
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }else{
            node* p = get_add(pos);
            newNode->prev = p->prev;
            newNode->next = p;
            p->prev->next = newNode;
            p->prev = newNode;
        }
        list_size++;
    }
    bool del(size_t index){
        if(index >= list_size){
            return false;
        }
        node* p = get_add(index);
        if(p == head && p == tail){
            head = nullptr;
            tail = nullptr;
        }else if(p == head){
            head = head->next;
            head->prev = nullptr;
        }else if(p == tail){
            tail = tail->prev;
            tail->next = nullptr;
        }else{
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        delete p;
        list_size--;
        return true;
    }
    void clear(){
        node* p = head;
        while(p != nullptr){
            node* tmp = p;
            p = p->next;
            delete tmp;
        }
        head = nullptr;
        tail = nullptr;
        list_size = 0;
    }
    size_t size() const{
        return list_size;
    }
    bool empty() const{
        return list_size == 0;
    }
    T& operator[](size_t index){
        if(index >= list_size){
            throw std::out_of_range("index out of range");
        }
        return get_add(index)->val;
    }
    const T& operator[](size_t index) const{
        if(index >= list_size){
            throw std::out_of_range("index out of range");
        }
        return get_add(index)->val;
    }
    linked_list& operator+=(const linked_list& other){
        node* p = other.head;
        while(p != nullptr){
            push_back(p->val);
            p = p->next;
        }
        return *this;
    }
    linked_list operator+(const linked_list& other) const{
        linked_list res(*this);
        res += other;
        return res;
    }
    bool operator==(const linked_list& other) const{
        if(list_size != other.list_size) return false;
        node* pa = head;
        node* pb = other.head;
        while(pa != nullptr){
            if(pa->val != pb->val) return false;
            pa = pa->next;
            pb = pb->next;
        }
        return true;
    }
    bool operator!=(const linked_list& other) const{
        return !(*this == other);
    }
};

#endif // LINKED_LIST_H_INCLUDED
