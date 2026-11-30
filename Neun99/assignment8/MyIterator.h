#pragma once
#include "Node.hpp"

template<typename T>
class MyIterator {
public:
    MyIterator(Node<T>* head);

    const T& get();
    const T& next();
    bool hasNext() const;
private:
    Node<T>* cursor;
};