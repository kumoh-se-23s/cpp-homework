#ifndef CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#define CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#include "SingleNode.h"


template<typename T>
class SinglyLinkedListIterator {
    SingleNode<T> *cur;
public:

    SinglyLinkedListIterator(SingleNode<T> *node = nullptr) : cur(node) {}

    T* peekItem() const;

    SinglyLinkedListIterator& getNext();

    bool hasNext() const;

};




#include "SinglyLinkedListIterator.tpp"
#endif //CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
