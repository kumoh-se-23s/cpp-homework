//
// Created by 김지환 on 11/29/26.
//

#ifndef CPP_HOMEWORK_MYLINKEDLIST_H
#define CPP_HOMEWORK_MYLINKEDLIST_H

#include "AdStudent.h"
#include "Comparator.h"
using namespace std;

template <typename T>
class MyLinkedList
{
    struct Node
    {
        Node& next = nullptr;

        T object=nullptr;

    public:
        Node() = default;
        explicit Node(T object) : object(object) {}
    };

    Node* head = nullptr;

public:
    MyLinkedList() = default;

    explicit MyLinkedList(const T* object) {
        Node newNode = new Node(object);
        head = newNode;
    }

    void sortedInsert(Comparator<T> comparator, T object) {
        Node newNode = new Node(object);

        Node prevNode = head;

        comparator
    }
};

#endif //CPP_HOMEWORK_MYLINKEDLIST_H
