#ifndef SINGLYLINKEDLIST_H
#define SINGLYLINKEDLIST_H

#include <iostream>
#include <utility>

#include "SingleNode.h"

template <typename T>
class SinglyLinkedList {
    SingleNode<T> *head = nullptr;
    int size = 0;
public:
    SinglyLinkedList() = default;

    SinglyLinkedList(SingleNode<T> *head);

    ~SinglyLinkedList();

    SinglyLinkedList(const SinglyLinkedList &singlyLinkedList) = delete;

    SinglyLinkedList(SinglyLinkedList &&singlyLinkedList) noexcept;

    SinglyLinkedList &operator=(const SinglyLinkedList &otherLinkedList) = delete;

    SinglyLinkedList &operator=(SinglyLinkedList &&otherLinkedList) noexcept;

    SingleNode<T> *getHead() const;

    int getSize() const;

    //노드 삽입 (단일 노드가 아닌경우 포함)
    SingleNode<T> *add(SingleNode<T> *node);

    //T 단건 삽입
    SingleNode<T> *add(T* item);

    const SingleNode<T> *find(const T& item) const;

    SingleNode<T> *find(const T& item);

    bool remove(const T& item);

    void clear();

private:
    //head 앞에 삽입하는 경우
    SingleNode<T> *addFirst(SingleNode<T> *node);

    //정렬되지 않은 여러개의 노드가 들어오는것을 가정 -> 정렬하며 삽입
    SingleNode<T> *addAll(SingleNode<T> *node);

    //단건 노드 삽입
    SingleNode<T> *addNode(SingleNode<T> *node);

    //head 삭제
    bool removeFirst(const T& item);

};

template <typename T>
std::ostream& operator<<(std::ostream& out, const SinglyLinkedList<T>& singlyLinkedList);

#include "SinglyLinkedList.tpp"
#endif // SINGLYLINKEDLIST_H