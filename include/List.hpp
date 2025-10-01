#ifndef LIST_HPP
#define LIST_HPP
#include <iostream>
#include <iterator>

template <typename T>
class List {
private:
    struct Node {
        T val;
        Node* next{nullptr};
        Node* prev{nullptr};
    };
    Node* head{nullptr};
    Node* tail{nullptr};
public:
    List() = default;
    List(size_t size, const T& val = T());
    List(const List& other);
    List(List&& other);
    ~List();
    void push_back(const T& val);
    void push_back(T&& val);
    void push_front(const T& val);
    void push_front(T&& val);
    void pop_back();
    void pop_front();
    void insert(Node* pos, const T& val);
    void erase(Node* pos);
    int find(const T& val);
};

#include "List.cpp"
#endif