#pragma once

template<typename T>
class SingleNode;

template<typename T>
SingleNode<T>::SingleNode(T *item, SingleNode *nextNode)
    : item(item), nextNode(nextNode) {}

template<typename T>
SingleNode<T>::SingleNode(T *item)
    : item(item), nextNode(nullptr) {}

template<typename T>
SingleNode<T>::SingleNode(SingleNode &&other) noexcept {
    this->item = other.item;
    this->nextNode = other.nextNode;

    other.item = nullptr;
    other.nextNode = nullptr;
}

template<typename T>
SingleNode<T>::~SingleNode() {
    delete this->item;
    this->nextNode == nullptr;
}

template <typename T>
SingleNode<T>& SingleNode<T>::operator=(SingleNode &&other) noexcept {
    if (this != &other) {
        delete item;
        this->item = other.item;
        this->nextNode = other.nextNode;
        other.item = nullptr;
        other.nextNode = nullptr;
    }

    return *this;
}

template<typename T>
SingleNode<T> * SingleNode<T>::getNext() const {
    return nextNode;
}

template<typename T>
const T &SingleNode<T>::getItem() const {
    return *item;
}

template<typename T>
T &SingleNode<T>::getItem() {
    return *item;
}

template<typename T>
void SingleNode<T>::setItem(T *item) {
    delete this->item;
    this->item = item;
}

template<typename T>
void SingleNode<T>::setNext(SingleNode<T> *next) {
    this->nextNode = next;
}

template<typename T>
std::ostream& operator<<(std::ostream &out, const SingleNode<T> &node) {
    out << node.getItem();
    return out;
}
