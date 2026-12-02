#pragma once

#include "SinglyLinkedListIterator.h"

template <typename T>
class SinglyLinkedListIterator;

template<typename T>
T* SinglyLinkedListIterator<T>::peekItem() const {
    return cur->getItem();
}

template<typename T>
SinglyLinkedListIterator<T>& SinglyLinkedListIterator<T>::getNext() {
    if (!hasNext()) {
        return *this;
    }

    cur = cur->getNext();

    return *this;
}

template<typename T>
bool SinglyLinkedListIterator<T>::hasNext() const {
    return cur != nullptr;
}