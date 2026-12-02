//
// Created by 김지환 on 11/29/26.
//

#ifndef CPP_HOMEWORK_MYLINKEDLIST_H
#define CPP_HOMEWORK_MYLINKEDLIST_H

#include "AdStudent.h"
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
    ~MyLinkedList()
    {
        Node* prevNode = head;
        Node* nextNode = head;

        while (nextNode != nullptr)
        {
            nextNode = prevNode->next;

            delete prevNode->object;
            delete prevNode;
        }
    }

    explicit MyLinkedList(const T* object) {
        Node newNode = new Node(object);
        head = newNode;
    }

    void sortedInsert(T* object) {
        Node* newNode = new Node(object);

        Node* prevNode = head;
        Node* currentNode = head;

        while (currentNode != nullptr)
        {
            if (currentNode->object > object)
            {
                newNode->next = currentNode;
                prevNode->next = newNode;
                return;
            }

            prevNode = currentNode;
            currentNode = currentNode->next;
        }
    }

    T* find(const string& input) {
        Node* currentNode = head;

        while (currentNode != nullptr)
        {
            if (currentNode->object == input)
            {
                return currentNode->object;
            }

            currentNode = currentNode->next;
        }

        return nullptr;
    }

    class Iterator
    {
        Node* currentNode = nullptr;

    public:
        explicit Iterator(Node* currentNode) : currentNode(currentNode) {}

        Iterator& operator++()
        {
            currentNode = currentNode->next;
            return *this;
        }

        T* operator*() const
        {
            return currentNode->object;
        }

        bool operator!=(Iterator iterator) const
        {
            if (currentNode != iterator.currentNode)
            {
                return true;
            }
            return false;
        }
    };

    Iterator begin()
    {
        return Iterator(head);
    }

    Iterator end()
    {
        return Iterator(nullptr);
    }
};

#endif //CPP_HOMEWORK_MYLINKEDLIST_H
