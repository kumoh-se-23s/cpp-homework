#ifndef CPP_HOMEWORK_MYLINKEDLIST_H
#define CPP_HOMEWORK_MYLINKEDLIST_H

#include "AdStudent.h"
using namespace std;

template <typename T> requires derived_from<T, AdStudent>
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
        Node* currentNode = head;

        while (currentNode != nullptr)
        {
            prevNode = currentNode;
            currentNode = currentNode->next;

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

        if (head == nullptr || *head->object > *object)
        {
            newNode->next = head;
            head = newNode;
            return;
        }

        while (currentNode != nullptr)
        {
            if (*currentNode->object > *object)
            {
                newNode->next = currentNode;
                prevNode->next = newNode;
                return;
            }

            prevNode = currentNode;
            currentNode = currentNode->next;
        }

        prevNode->next = newNode;
    }

    T* find(const string& input) {
        Node* currentNode = head;

        while (currentNode != nullptr)
        {
            if (*currentNode->object == input)
            {
                return currentNode->object;
            }

            currentNode = currentNode->next;
        }

        return nullptr;
    }

    void deleteNode(const string& input) {
        Node* prevNode = head;
        Node* currentNode = head;

        if (*head->object == input)
        {
            head = head->next;
            delete currentNode->object;
            delete currentNode;
            return;
        }

        while (currentNode != nullptr)
        {
            if (*currentNode->object == input)
            {
                prevNode->next = currentNode->next;
                delete currentNode->object;
                delete currentNode;
                return;
            }

            prevNode = currentNode;
            currentNode = currentNode->next;
        }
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

        bool operator!=(const Iterator& iterator) const
        {
            return currentNode != iterator.currentNode;
        }
    };

    Iterator begin() const
    {
        return Iterator(head);
    }

    Iterator end() const
    {
        return Iterator(nullptr);
    }
};

#endif
