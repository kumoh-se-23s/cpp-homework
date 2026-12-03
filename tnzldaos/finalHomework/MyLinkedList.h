#ifndef CPP_HOMEWORK_MYLINKEDLIST_H
#define CPP_HOMEWORK_MYLINKEDLIST_H

#include <string>
using namespace std;

template <typename T>
class MyLinkedList
{
    struct Node
    {
        Node* next = nullptr;

        T* object;

    public:
        Node() = default;
        explicit Node(T* object) : object(object) {}
    };

    Node* head = nullptr;

public:
    MyLinkedList() = default;
    ~MyLinkedList();

    explicit MyLinkedList(const T* object);

    void sortedInsert(T* object);

    T* find(const string& input);

    void deleteNode(const string& input);

    class Iterator
    {
        Node* currentNode = nullptr;

    public:
        explicit Iterator(Node* currentNode);

        Iterator& operator++();

        T* operator*() const;

        bool operator!=(const Iterator& iterator) const;
    };

    Iterator begin() const;

    Iterator end() const;
};

#include "MyLinkedList.tpp"

#endif
