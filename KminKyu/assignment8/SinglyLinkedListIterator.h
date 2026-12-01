//
// Created by lhetl on 2026-12-02.
//

#ifndef CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#define CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#include "SingleNode.h"


template<typename T>
class SinglyLinkedListIterator {
    SingleNode<T> *cur;
public:

    SinglyLinkedListIterator(SingleNode<T> *node = nullptr) : cur(node) {}

    T &operator*() const;

    T *operator->() const;

    SinglyLinkedListIterator &operator++();

    bool operator==(const SinglyLinkedListIterator &o) const;

    bool operator!=(const SinglyLinkedListIterator &o) const;
};


#include "SinglyLinkedListIterator.tpp"
#endif //CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
