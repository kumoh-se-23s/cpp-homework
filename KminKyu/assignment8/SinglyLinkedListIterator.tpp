#pragma once

#include "SinglyLinkedListIterator.h"

template <typename T>
class SinglyLinkedListIterator;

template <typename T>
T &SinglyLinkedListIterator<T>::operator*() const {
    return cur->getItem();
}

template <typename T>
T *SinglyLinkedListIterator<T>::operator->() const {
    return &cur->getItem();
}

template <typename T>
SinglyLinkedListIterator &SinglyLinkedListIterator<T>::operator++() {
    cur = cur->getNext(); return *this;
}

template <typename T>
bool SinglyLinkedListIterator<T>::operator==(const SinglyLinkedListIterator &o) const {
    return cur == o.cur;
}

template <typename T>
bool SinglyLinkedListIterator<T>::operator!=(const SinglyLinkedListIterator &o) const {
    return cur != o.cur;
}