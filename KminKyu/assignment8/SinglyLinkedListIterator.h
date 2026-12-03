#ifndef CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#define CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
#include "SingleNode.h"


template<typename T>
class SinglyLinkedListIterator {
    SingleNode<T> *cur;
public:

    SinglyLinkedListIterator(SingleNode<T> *node = nullptr) : cur(node) {}

    //노드의 아이템 꺼내오기
    T* peekItem() const;

    //cursor를 다음 노드로 변경
    SinglyLinkedListIterator& getNext();

    bool hasNext() const;

};




#include "SinglyLinkedListIterator.tpp"
#endif //CPP_HOMEWORK_GIT_SINGLYLINKEDLISTITERATOR_H
