#ifndef LIST_CPP
#define LIST_CPP
#include "List.hpp"
#include <utility>

template <typename T>
List<T>::List(size_t size, const T& val) {
    Node* tmp = new Node*(val, nullptr, nullptr);
    head = tmp;
    tail = tmp;
    Node* cur = head;
    for(int i = 1; i < size; ++i) {
        tmp = new Node*(val, cur, nullptr);
        cur->next = tmp;
        cur = tmp;
    }
    tail = cur; 
}

template <typename T>
List<T>::List(const List& other) {
    if(!other.head) {
        return;
    }
    Node* tmp = new Node*(other.head->val, nullptr, nullptr);
    head = tmp;
    tail = tmp;
    Node* cur = head;
    Node* ocur = other.head;
    while(ocur) {
        tmp = new Node(other.ocur->val, cur, nullptr);
        cur->next = tmp;
        cur = tmp;
        ocur = ocur->next;
    }
    tail = cur;
}

template <typename T>
List<T>::List(List&& other) {
    if(!other.head) {
        return;
    }
    Node* cur = head;
    Node* ocur = other.head;
    while(ocur) {
        cur = ocur;
        ocur = ocur->next;
        cur = cur->next;
    }
    tail = other.tail;
    other.tail = nullptr;
    other.head = nullptr;
}

template <typename T>
List<T>::~List() {
    Node* cur = head;
    while(cur) {
        Node* tmp = cur;
        cur = cur->next;
        delete(tmp);
    }
}

template <typename T>
void List<T>::push_back(const T& val) {
    Node* new_node = new Node(val, tail, nullptr);
    tail->next = new_node;
    tail = new_node;
}

template <typename T>
void List<T>::push_back(T&& val) {
    Node* new_node = new Node(std::move(val), tail, nullptr);
    tail->next = new_node;
    tail = new_node;
}

template <typename T>
void List<T>::push_front(const T& val) {
    Node* new_node = new Node(val, nullptr, head);
    head->prev = new_node; 
    head = new_node;
}

template <typename T>
void List<T>::push_front(T&& val) {
    Node* new_node = new Node(std::move(val), nullptr, head);
    head->prev = new_node; 
    head = new_node;
}

template <typename T>
void List<T>::pop_back() {
    Node* tmp = tail;
    tail = tail->prev;
    delete(tmp);
    tail->next = nullptr;
}

template <typename T>
void List<T>::pop_front() {
    Node* tmp = head;
    head = head->next;
    delete(head);
    head->prev = nullptr;
}

template <typename T>
void List<T>::insert(Node* pos, const T& val) {
    Node* new_node = new Node(std::move(val), pos, pos->next);
    pos->next->prev = new_node;
    pos->next = new_node;
}

template <typename T>
void List<T>::erase(Node* pos) {
    Node* tmp = pos;
    Node* prev = pos->prev;
    pos->prev->next = pos->next;
    pos->next->prev = prev;
}

template <typename T>
int List<T>::find(const T& val) {
    Node* cur = head;
    int count = 0;
    while(cur) {
        if(cur->val == val) {
            return count;
        }
        ++count;
        cur = cur->next;
    }
    return -1;
}

#endif